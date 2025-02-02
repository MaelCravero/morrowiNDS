#include "esm.h"

// https://en.uesp.net/morrow/tech/mw_esm.txt

#include <nf_lib.h>

#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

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
  int32_t header1; // Unknown value, usually 0 (deleted/ignored flag?).
  int32_t flags;   // 0x00002000 = Blocked, 0x00000400 = Persistant
  ESMSubRecord subrecords[]; // TODO proper handling of subrecords
} ESMRecord;

// Number of records in Morrowind.esm
#define INDEX_SIZE 48296

// Map each record to its offset in the .esm file.
long ESMIndex[INDEX_SIZE] = {0};

ESMRecord *getRecord(FILE *f, size_t idx) {
  assert(idx < INDEX_SIZE);

  ESMRecord *r = malloc(sizeof(ESMRecord));

  unsigned long offset = ESMIndex[idx];

  char s[32] = {0};
  snprintf(s, 32, "offset for %d is 0x%lx", idx, offset);
  NF_WriteText(1, 0, 1, 5, s);

  int check = fseek(f, offset, SEEK_SET);
  assert(check != -1);

  size_t read = fread(r, sizeof(ESMRecord), 1, f);

  r = realloc(r, sizeof(ESMRecord) + r->size);
  read = fread(r->subrecords, r->size, 1, f);

  return r;
}

int getNextRecord(FILE *f, size_t f_size, ESMRecord *r) {
  if (ftell(f) >= f_size)
    return 0;

  size_t read = fread(r, sizeof(ESMRecord), 1, f);
  // assert(read == sizeof(ESMRecord));

  return 1;
}

int checkESM(const char *filename) {
  // int fd = my_open(MORROWIND_ESM, O_RDONLY, 0);
  // free(s);
  //
  NF_WriteText(1, 0, 1, 5, "Indexing ESM...");
  NF_UpdateTextLayers();

  char s[32] = {0};

  FILE *f = fopen(filename, "r");

  struct stat file_info;
  stat(filename, &file_info);

  size_t idx = 0;

  ESMRecord rec = {0};

  ESMIndex[idx] = ftell(f);
  assert(ESMIndex[idx] != -1);

  // while (ftell(f) < file_info.st_size) {
  while (getNextRecord(f, file_info.st_size, &rec)) {
    // size_t read = fread(&rec, sizeof(ESMRecord), 1, f);
    char name[5] = {rec.name[0], rec.name[1], rec.name[2], rec.name[3], 0};

    snprintf(s, 32, "%5d/%d (%s)", idx, INDEX_SIZE, name);
    NF_WriteText(1, 0, 1, 6, s);
    NF_UpdateTextLayers();

    // ESMRecord *rec = (ESMRecord *)(map + pos);
    idx++;
    fseek(f, rec.size, SEEK_CUR);
    ESMIndex[idx] = ftell(f);
    assert(ESMIndex[idx] != -1);
  }

  snprintf(s, 32, "%d records found", idx);
  NF_WriteText(1, 0, 1, 7, s);
  NF_UpdateTextLayers();

  int ips = 20793;

  ESMRecord *ips_rec = getRecord(f, ips);
  char name[5] = {ips_rec->name[0], ips_rec->name[1], ips_rec->name[2],
                  ips_rec->name[3], 0};

  snprintf(s, 32, "%d is %s", ips, name);
  NF_WriteText(1, 0, 1, 8, s);
  NF_UpdateTextLayers();

  // ESMSubRecord sub = {0};
  // getNextRecord(int *f, size_t f_size, ESMRecord *r)
  char* cell_name = (char*)ips_rec->subrecords[0].data;

  if (NameEquals(ips_rec->name, "CELL")) {
    NF_WriteText(1, 0, 1, 9, cell_name);
  }

  free(ips_rec);
  fclose(f);

  return idx;
}
