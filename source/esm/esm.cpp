#include "esm.h"
#include "esm/tes3.h"
#include "nf.h"

#include <cstring>
#include <nf_lib.h>

#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <sys/stat.h>
#include <unistd.h>

#include "esm/cell.h"
#include "esm/misc.h"
#include "esm/skil.h"
#include "esm/stat.h"
#include "esm/tes3.h"

void ESMSubRecord::dump() const {
    auto diff = (size_t)data - (size_t)this;
    fprintf(stderr,
            "  %s(%d 0x%08x) @ %p (data: %p, offset %zu, val: %x %x %x %x)\n",
            name.str().c_str(), size, size, this, data, diff, data[0], data[1],
            data[2], data[3]);
}

void ESMRecord::dump() const {
    fprintf(stderr, "%s(%ld 0x%08lx)\n", name.str().c_str(), size, size);

    if (name == "TES3")
        TES3::dump(this);
    else if (name == "CELL")
        CELL::dump(this);
    else if (name == "MISC")
        MISC::dump(this);
    else if (name == "SKIL")
        SKIL::dump(this);
    else if (name == "STAT")
        STAT::dump(this);
    else
        assert(false && "Unimplemented");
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
        unsigned read = fread(&r, sizeof(char), sizeof(ESMRecord), f);
        assert(read == sizeof(ESMRecord));

        // char name[5] = {r.name[0], r.name[1], r.name[2], r.name[3], 0};
        snprintf(s, 32, "%5d/%d (%s)", idx, NB_RECORDS, r.name.str().c_str());
        nf::write_text(6, s);

        char buffer[100] = {0};
        unsigned to_read = r.size > 100 ? 100 : r.size;
        read = fread(buffer, sizeof(char), to_read, f);
        assert(read == to_read);
        fseek(f, r.size - to_read, SEEK_CUR);

        if (reinterpret_cast<ESMSubRecord *>(buffer)->name == "NAME") {
            const char *str = buffer + sizeof(ESMSubRecord);
            std::string name(str);

            if (!name.empty())
                RecordNameToOffset[name] = ROIndex[idx];
        }

        idx++;
    } while (ftell(f) < fsize);

    snprintf(s, 32, "%d records found", idx);
    nf::write_text(7, s);
}

uptr<ESMRecord> ESM::getRecord(unsigned idx) {
    assert(idx < NB_RECORDS);

    long offset = ROIndex[idx];

    char s[32] = {0};
    snprintf(s, 32, "offset for %d is 0x%lx", idx, offset);
    nf::write_text(5, s);

    return getRecordAtOffset(offset);
}

uptr<ESMRecord> ESM::getRecordAtOffset(unsigned offset) {
    ESMRecord *r = (ESMRecord *)malloc(sizeof(ESMRecord));

    int check = fseek(f, offset, SEEK_SET);
    assert(check != -1);

    unsigned read = fread(r, sizeof(char), sizeof(ESMRecord), f);
    assert(read == sizeof(ESMRecord));

    r = (ESMRecord *)realloc(r, sizeof(ESMRecord) + r->size);

    read = fread(r->subrecords, sizeof(char), r->size, f);
    assert(read == r->size);

    return uptr<ESMRecord>(r);
}

uptr<ESMRecord> ESM::getRecordByName(const std::string &name) {
    return getRecordAtOffset(RecordNameToOffset[name]);
}
