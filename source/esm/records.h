#pragma once

#include <cassert>
#include <string>

#include "esm/esm-record.h"
#include "records-dump.h"

// Records are defined as a series of mixins, which are inherited by
// the specific structures. They each define a field, with behavior for parsing
// (in the constructor) and dumping (through a dump method). A main interface,
// IRecord, is used to provide type erasure where needed, and each record can be
// define using the main record constructor, simply called R. It takes as
// template parameters the mixins that correspond to the field, and inherits
// from them as well as two specific structs RecordBegin and RecordEnd which are
// used to record the beginning and end of the parsing (including checking that
// the parsing is coherent and that no field was skipped).

/// Interface representing any kind of concrete record.
struct IRecord {
    inline virtual const std::string *get_id() const { return nullptr; }
    inline virtual const std::string *get_model() const { return nullptr; }
    inline virtual const std::string *get_name() const { return nullptr; }
    inline virtual const std::string *get_icon() const { return nullptr; }
    inline virtual const std::string *get_script() const { return nullptr; }

    inline virtual void dump() const = 0;
};

/// Start parsing a record, checking that it is the of correct kind.
struct RecordBegin {
    RecordBegin(const ESMRecord &r, const char *kind)
        : field(r.begin()), kind(kind) {
        if (r.name != kind) {
            fprintf(stderr, "[ERROR] Record is %s but expected %s\n",
                    r.name.str().c_str(), kind);
            assert(false && "Bad record parsing");
        }
    }

  protected:
    /// Iterator used by other mixins to parse the record.
    ESMRecord::iterator field;
    const char *kind;
};

/// Complete the parsing of a record, checking that its end was reached.
struct RecordEnd {
    RecordEnd(const ESMRecord &r, const char *kind,
              ESMRecord::iterator &field) {
        if (field != r.end()) {
            fprintf(stderr, "[ERROR] Unexpected field in %s: ", kind);
            field->dump();
            fprintf(stderr, "\n");
            assert(false && "Incomplete record parsing");
        }
    }
};

/// Trampoline struct to call the dump method of mixins.
template <typename T> struct Dumper {
    Dumper(const T *field) {
        assert(field);
        field->_dump();
    }
};

/// Dump all mixins Ts of a type T.
template <typename T, typename... Ts> struct DumpAll : Dumper<Ts>... {
    DumpAll(const T *r) : Dumper<Ts>(static_cast<const Ts *>(r))... {}
};

/// Main record generator, taking mixins as template arguments.
template <typename... Ts>
struct R : virtual IRecord, RecordBegin, public Ts..., RecordEnd {
    R(const ESMRecord &r, const char *kind)
        : RecordBegin(r, kind), Ts(field)..., RecordEnd(r, kind, field) {}

    void dump() const override {
        std::string id = kind;
        SUBFIELD_START();
        DumpAll<R, Ts...> dump(this);
        SUBFIELD_END();
    }
};

/// Shorthand to define record constructors with the proper kind.
#define CTOR(KIND)                                                             \
    KIND(const ESMRecord &r) : R(r, #KIND) {}

/// Aggregate mixins to be used as subrecords in other records' fields.
template <typename... Ts> struct SubR : virtual IRecord, Ts... {
    SubR(ESMRecord::iterator &field) : Ts(field)... {}

    void dump(std::string id) const {
        SUBFIELD_START();
        DumpAll<SubR, Ts...> dump(this);
        SUBFIELD_END();
    }

    void dump() const override {
        assert(false && "Call dump(std::string) instead");
    }
};
