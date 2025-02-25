#pragma once

#include <memory>

#include "esm/esm-name.h"
#include "esm/esm-sub-record.h"

struct IRecord; // Forward declaration of record interface type.

/// Raw unparsed record from ESM file.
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

        iterator(const ESMRecord &r, unsigned offset = 0);

        bool operator==(iterator other) const;
        bool operator!=(iterator other) const;
        reference operator*() const;
        pointer operator->();
        iterator &operator++();
        iterator operator++(int);
        void dump() const;
    };

    iterator begin() const { return iterator(*this); }
    iterator end() const { return iterator(*this, size); }

    void dump() const;

    void check_bytes() const;
    std::unique_ptr<IRecord> parse() const;
};
