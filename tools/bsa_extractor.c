#include "common.h"
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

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

typedef struct {
    BSAHeader* header;
    BSAFileMeta *metadata;
    BSANameOffset *name_offsets;
    char *filenames;
    BSANameHash *hashes;
    int8_t *data;
} BSA;

void extract(const BSA bsa, char *dir, int id) {
    char *filename = bsa.filenames + bsa.name_offsets[id];
    char *file = strcpy(malloc(strlen(dir) + strlen(filename) + 2), dir);
    // file = strcpy(malloc(strlen(file) + 1), file);
    file = strcat(strcat(file, "/"), filename);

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

        int8_t *res_data = bsa.data + bsa.metadata[id].offset;
        size_t size = bsa.metadata[id].size;

        my_write(res_fd, res_data, size);

        my_close(res_fd);
    } else {
        char s[128] = {0};
        snprintf(s, 127, "mkdir -p %s/$(dirname %s)", dir, file);
        char *argv[] = {
            "/bin/sh",
            "-c",
            s,
            NULL,
        };
        execvp(argv[0], argv);
    }
}

// Followed by raw data.
int main(int argc, char **argv) {
    assert(argc > 1);

    int fd = my_open(argv[1], O_RDONLY, 0);

    size_t file_size = get_file_size(fd);
    int8_t *map = my_mmap(fd, file_size);

    BSA bsa = {0};

    bsa.header = (BSAHeader *)map;

    assert(bsa.header->magic_number == 0x00000100);

    printf("BSA has offset 0x%08x and contains %d files.\n",
           bsa.header->hashtbl_offset, bsa.header->nb_files);

    bsa.metadata = (BSAFileMeta *)(map + sizeof(BSAHeader));
    bsa.name_offsets =
        (BSANameOffset *)(map + sizeof(BSAHeader) +
                          bsa.header->nb_files * sizeof(BSAFileMeta));

    bsa.filenames = (char *)(map + sizeof(BSAHeader) +
                               bsa.header->nb_files * (sizeof(BSAFileMeta) +
                                                   sizeof(BSANameOffset)));

    bsa.hashes =
        (BSANameHash *)(map + sizeof(BSAHeader) + bsa.header->hashtbl_offset);

    bsa.data = (map + sizeof(BSAHeader) + bsa.header->hashtbl_offset +
                    sizeof(BSANameHash) * bsa.header->nb_files);

    if (argc == 2) {
        for (int i = 0; i < bsa.header->nb_files; i++) {
            printf("[%5d] %s -> size %d, offset 0x%x\n", i,
                   bsa.filenames + bsa.name_offsets[i], bsa.metadata[i].size,
                   bsa.metadata[i].offset);
        }
    } else {
        printf("Extracting to %s.\n", argv[1]);
        for (int i = 0; i < bsa.header->nb_files; i++) {
            extract(bsa, argv[2], i);
        }
    }

    my_unmap(map, fd, file_size);

    close(fd);

    return 0;
}
