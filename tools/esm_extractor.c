#include "common.h"

#define MORROWIND_ESM MORROWIND_DATA_FILES "/Morrowind.esm"

// https://en.uesp.net/morrow/tech/mw_esm.txt

int NameEquals(char name[4], const char *str) {
  return name[0] == str[0] && name[1] == str[1] && name[2] == str[2] &&
         name[3] == str[3];
}

typedef struct {
  char name[4];
  int32_t size;
  int8_t data[];
} ESMSubRecord;

typedef struct {
  char name[4]; // 4-byte record name string (not null-terminated)
  int32_t size; // Size of the record not including the 16 bytes of header data.
  int32_t header1;     // Unknown value, usually 0 (deleted/ignored flag?).
  int32_t flags;       // 0x00002000 = Blocked, 0x00000400 = Persistant
  ESMSubRecord subrecords[]; // TODO proper handling of subrecords
} ESMRecord;

int main(void) {
  int fd = my_open(MORROWIND_ESM, O_RDONLY, 0);

  size_t file_size = get_file_size(fd);

  int8_t *map = my_mmap(fd, file_size);

  size_t pos = 0;
  size_t count = 0;

  while (pos < file_size) {
    ESMRecord *rec = (ESMRecord *)(map + pos);

    if (NameEquals(rec->name, "CELL")) {
      char name[5] = {rec->name[0], rec->name[1], rec->name[2], rec->name[3], 0};
      char* cell_name = (char*)rec->subrecords[0].data;
      printf("[%5zu @ 0x%08zx] %s, size %d : %s\n", count, pos, name, rec->size, cell_name);
    }

    count++;
    pos += 16 + rec->size;
  }

  my_unmap(map, fd, file_size);
  my_close(fd);

  return 0;
}
