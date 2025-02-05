#pragma once

#include <cassert>
#include <cstdint>
#include <cstring>
#include <memory>
#include <string>
#include <unordered_map>

#include "memory.h"

// https://en.uesp.net/morrow/tech/mw_esm.txt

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

inline bool operator!=(const ESMName &name, const char *other) {
    return !(name == other);
}

struct ESMSubRecord {
    ESMName name;
    // NOTE: wiki says this size should be 4 bytes, but this messes things up (a
    // lot). I think it's only supposed to be 1 byte here, or at least this is
    // what seems to make the most sense when parsing. No idea what the
    // remaining 3 bytes are for...
    uint8_t size;
    uint32_t blank : 24;
    uint8_t data[];

    void dump() const;

    /// Unsafe cast of data.
    template <typename T> T data_as() const {
        T res;
        memcpy(&res, data, size);
        return res;
    }

    const char *data_as_string() const {
        return reinterpret_cast<const char *>(data);
    }
};

struct ESMRecord {
    ESMName name; // 4-byte record name string (not null-terminated)
    uint32_t
        size; // Size of the record not including the 16 bytes of header data.
    uint32_t header1; // Unknown value, usually 0 (deleted/ignored flag?).
    uint32_t flags;   // 0x00002000 = Blocked, 0x00000400 = Persistant
    ESMSubRecord subrecords[]; // TODO proper handling of subrecords

    struct iterator {
        const int8_t *const start;
        uint32_t offset;

        using iterator_category = std::forward_iterator_tag;
        using value_type = const ESMSubRecord *;
        using difference_type = long;
        using pointer = value_type;
        using reference = value_type;
        iterator(const ESMRecord &r, unsigned offset = 0)
            : start(reinterpret_cast<const int8_t *>(r.subrecords)),
              offset(offset) {}

        bool operator==(iterator other) const {
            return start == other.start && offset == other.offset;
        }

        bool operator!=(iterator other) const { return !(*this == other); }

        reference operator*() const {
            return reinterpret_cast<pointer>(start + offset);
        }

        pointer operator->() { return **this; }

        iterator &operator++() {
            auto SubSize = (*this)->size;
            SubSize += sizeof(ESMSubRecord);
            offset += SubSize;
            return *this;
        }

        iterator operator++(int) {
            iterator res = *this;
            ++(*this);
            return res;
        }

        void dump() const {
            auto rec = **this;
            fprintf(stderr, "iterator(%p + %ld, %s, %d, %x %x %x %x)\n", start,
                    offset, rec->name.str().c_str(), rec->size, rec->data[0],
                    rec->data[1], rec->data[2], rec->data[3]);
        }
    };
    iterator begin() const { return iterator(*this); }
    iterator end() const { return iterator(*this, size); }
    void dump() const;

    void check_bytes() const {
        int8_t *bytes = (int8_t *)subrecords;

        for (unsigned i = 0; i < size; i++) {
            fprintf(stderr, "<%3d> 0x%02x\n", i, bytes[i]);
        }
    }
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
