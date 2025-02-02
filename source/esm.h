#pragma once

#include <cstdint>
#include <memory>
#include <string>

#include "memory.h"

struct ESMName {
  char chars[4];

  inline std::string str() const {
    char str[5] = {chars[0], chars[1], chars[2], chars[3], 0};
    return std::string(str);
  }
};

inline bool operator==(const ESMName &name, const char *other) {
  return name.chars[0] == other[0] && name.chars[1] == other[1] &&
         name.chars[2] == other[2] && name.chars[3] == other[3];
}

struct ESMSubRecord {
  ESMName name;
  int32_t size;
  int8_t data[];
};

struct ESMRecord {
  ESMName name; // 4-byte record name string (not null-terminated)
  int32_t size; // Size of the record not including the 16 bytes of header data.
  int32_t header1; // Unknown value, usually 0 (deleted/ignored flag?).
  int32_t flags;   // 0x00002000 = Blocked, 0x00000400 = Persistant
  ESMSubRecord subrecords[]; // TODO proper handling of subrecords

  const char *get_cell_name() const;
};

class ESM {
private:
  std::string filename;
  FILE *f;
  long fsize;

  // Number of records in Morrowind.esm
  static constexpr unsigned NB_RECORDS = 48296;

  // Record offset index.
  long ROIndex[NB_RECORDS];

public:
  ESM() = delete;
  ESM(const ESM &) = delete;
  ESM(std::string filename);
  ~ESM();

  void fillROIndex();

  uptr<ESMRecord> getRecord(unsigned idx);
};
