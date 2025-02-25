#pragma once

#include <cassert>
#include <cstdint>
#include <cstring>
#include <memory>
#include <optional>
#include <string>
#include <unordered_map>
#include <variant>

#include "esm-record.h"
#include "memory.h"

// https://en.uesp.net/morrow/tech/mw_esm.txt
class ESM {
  private:
    std::string filename;
    FILE *f;
    long fsize;

    // Number of records in Morrowind.esm
    static constexpr unsigned NB_RECORDS = 48296;

    // Record offset index.
    long ROIndex[NB_RECORDS];

    // Record name index.
    std::unordered_map<std::string, long> RecordNameToOffset;

  public:
    ESM() = delete;
    ESM(const ESM &) = delete;
    ESM(std::string filename);
    ~ESM();

    void fillROIndex();

    uptr<ESMRecord> getRecord(unsigned idx);
    uptr<ESMRecord> getRecordAtOffset(unsigned offset);
    uptr<ESMRecord> getRecordByName(const std::string &name);
};
