#include "esm/esm-sub-record.h"

void ESMSubRecord::dump() const {
    auto diff = (size_t)data - (size_t)this;
    fprintf(stderr,
            "  %s(%d 0x%08x) @ %p (data: %p, offset %zu, val: %x %x %x %x)\n",
            name.str().c_str(), size, size, this, data, diff, data[0], data[1],
            data[2], data[3]);
}
