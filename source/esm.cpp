#include "esm.h"
#include "nf.h"

// https://en.uesp.net/morrow/tech/mw_esm.txt

#include <nf_lib.h>

#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <sys/stat.h>
#include <unistd.h>

const char *ESMRecord::get_cell_name() const {
  if (name == "CELL") {
    return (const char*) subrecords[0].data;
  }
  return nullptr;
}

ESM::ESM(std::string filename) : filename(filename) {
  f = fopen(filename.c_str(), "r");

  assert(f && "Could not open file");

  struct stat file_info;
  stat(filename.c_str(), &file_info);

  fsize = file_info.st_size;

  assert(fsize && "File is empty");
}

ESM::~ESM() { fclose(f); }

void ESM::fillROIndex() {
  nf::write_text(5, "Indexing ESM...");

  int idx = 0;

  ESMRecord r;

  char s[32] = {0};

  do {
    ROIndex[idx] = ftell(f);
    assert(ROIndex[idx] != -1);
    long read = fread(&r, sizeof(ESMRecord), 1, f);

    // char name[5] = {r.name[0], r.name[1], r.name[2], r.name[3], 0};
    snprintf(s, 32, "%5d/%d (%s)", idx, NB_RECORDS, r.name.str().c_str());
    nf::write_text(6, s);
    idx++;
    fseek(f, r.size, SEEK_CUR);
  } while (ftell(f) < fsize);

  snprintf(s, 32, "%d records found", idx);
  nf::write_text(7, s);
}

uptr<ESMRecord> ESM::getRecord(unsigned idx) {
  assert(idx < NB_RECORDS);

  ESMRecord *r = (ESMRecord *)malloc(sizeof(ESMRecord));
  long offset = ROIndex[idx];

  char s[32] = {0};
  snprintf(s, 32, "offset for %d is 0x%lx", idx, offset);
  nf::write_text(5, s);

  int check = fseek(f, offset, SEEK_SET);
  assert(check != -1);

  size_t read = fread(r, sizeof(ESMRecord), 1, f);

  r = (ESMRecord *)realloc(r, sizeof(ESMRecord) + r->size);
  read = fread(r->subrecords, r->size, 1, f);

  return uptr<ESMRecord>(r);
}
