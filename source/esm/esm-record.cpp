#include "esm/esm-record.h"

#include "esm/acti.h"
#include "esm/appa.h"
#include "esm/book.h"
#include "esm/cell.h"
#include "esm/clot.h"
#include "esm/cont.h"
#include "esm/door.h"
#include "esm/ingr.h"
#include "esm/ligh.h"
#include "esm/misc.h"
#include "esm/prob.h"
#include "esm/skil.h"
#include "esm/stat.h"
#include "esm/tes3.h"

ESMRecord::iterator::iterator(const ESMRecord &r, unsigned offset)
    : start(reinterpret_cast<const int8_t *>(r.subrecords)), offset(offset) {}

bool ESMRecord::iterator::operator==(iterator other) const {
    return start == other.start && offset == other.offset;
}

bool ESMRecord::iterator::operator!=(iterator other) const {
    return !(*this == other);
}

ESMRecord::iterator::reference ESMRecord::iterator::operator*() const {
    return reinterpret_cast<pointer>(start + offset);
}

ESMRecord::iterator::pointer ESMRecord::iterator::operator->() {
    return **this;
}

ESMRecord::iterator &ESMRecord::iterator::operator++() {
    auto SubSize = (*this)->size;
    SubSize += sizeof(ESMSubRecord);
    offset += SubSize;
    return *this;
}

ESMRecord::iterator ESMRecord::iterator::operator++(int) {
    iterator res = *this;
    ++(*this);
    return res;
}

void ESMRecord::iterator::dump() const {
    auto rec = **this;
    fprintf(stderr, "iterator(%p + %ld, %s, %d, %x %x %x %x)\n", start, offset,
            rec->name.str().c_str(), rec->size, rec->data[0], rec->data[1],
            rec->data[2], rec->data[3]);
}

void ESMRecord::dump() const {
    fprintf(stderr, "%s(%ld 0x%08lx)\n", name.str().c_str(), size, size);
}

void ESMRecord::check_bytes() const {
    int8_t *bytes = (int8_t *)subrecords;

    for (unsigned i = 0; i < size; i++) {
        fprintf(stderr, "<%3d> 0x%02x\n", i, bytes[i]);
    }
}
#define PARSE(NAME)                                                            \
    if (name == #NAME)                                                         \
    return std::make_unique<NAME>(*this)

std::unique_ptr<IRecord> ESMRecord::parse() const {
    PARSE(ACTI);
    PARSE(APPA);
    // FIXME currently broken, most likely due to unterminated strings
    // PARSE(BOOK);
    PARSE(CELL);
    PARSE(CLOT);
    PARSE(CONT);
    PARSE(DOOR);
    PARSE(INGR);
    PARSE(LIGH);
    PARSE(MISC);
    PARSE(PROB);
    PARSE(STAT);
    PARSE(SKIL);

    return nullptr;
}
