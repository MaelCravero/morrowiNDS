#include "common.h"
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#define MORROWIND_BSA MORROWIND_DATA_FILES "/Morrowind.bsa"

typedef struct {
    int32_t magic_number;   // Magic number (0x00000100).
    int32_t hashtbl_offset; // Offset of the hash table in the file, minus the
                            // header size (12).
    int32_t nb_files;       // Number of files in the BSA.
} BSAHeader;

typedef struct {
    int32_t size;   // Size of the file.
    int32_t offset; // Offset of the file in the data section.
} BSAFileMeta;

typedef uint32_t BSANameOffset; // Offset of the filename relative to the start
                                // of the Names section.

// Followed by all lowercase ASCII filenames.

typedef uint64_t BSANameHash; // Filename hashes, used as the sort key for all
                              // record except raw file data.

// Followed by raw data.
int main(int argc, char **argv) {
    int fd = my_open(MORROWIND_BSA, O_RDONLY, 0);

    size_t file_size = get_file_size(fd);
    int8_t *map = my_mmap(fd, file_size);

    BSAHeader *header = (BSAHeader *)map;

    assert(header->magic_number == 0x00000100);

    printf("BSA has offset 0x%08x and contains %d files.\n",
           header->hashtbl_offset, header->nb_files);

    BSAFileMeta *metadata = (BSAFileMeta *)(map + sizeof(BSAHeader));
    BSANameOffset *name_offsets =
        (BSANameOffset *)(map + sizeof(BSAHeader) +
                          header->nb_files * sizeof(BSAFileMeta));

    char *filenames = (char *)(map + sizeof(BSAHeader) +
                               header->nb_files * (sizeof(BSAFileMeta) +
                                                   sizeof(BSANameOffset)));

    BSANameHash *hashes =
        (BSANameHash *)(map + sizeof(BSAHeader) + header->hashtbl_offset);

    int8_t *data = (map + sizeof(BSAHeader) + header->hashtbl_offset +
                    sizeof(BSANameHash) * header->nb_files);

    if (argc == 1) {
        for (int i = 0; i < header->nb_files; i++) {
            printf("[%5d] %s -> size %d, offset 0x%x\n", i,
                   filenames + name_offsets[i], metadata[i].size,
                   metadata[i].offset);
        }
    } else {
        int id = atoi(argv[1]);

        char *file = filenames + name_offsets[id];
        file = strcpy(malloc(strlen(file) + 1), file);

        for (char *p = file; *p; p++) {
            if (*p == '\\') {
                *p = '/';
                break;
            }
        }

        printf("Extracting %d %s\n", id, file);

        pid_t parent = getpid();
        pid_t pid = fork();

        assert(pid != -1);

        if (pid > 0) {
            int status;
            waitpid(pid, &status, 0);

            int res_fd =
                my_open(file, O_RDWR | O_CREAT | O_APPEND, S_IRUSR | S_IWUSR);

            int8_t *res_data = data + metadata[id].offset;
            size_t size = metadata[id].size;

            my_write(res_fd, res_data, size);
        } else {
            char s[128] = {0};
            snprintf(s, 128, "mkdir -p $(dirname %s)", file);
            char *argv[] = {
                "/bin/sh",
                "-c",
                s,
                NULL,
            };
            execvp(argv[0], argv);
        }
    }

    my_unmap(map, fd, file_size);

    close(fd);

    return 0;
}
