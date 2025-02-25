#pragma once

// Parsing macros.

/// Mandatory field.
#define FIELD(NAME, FIELD)                                                     \
    assert(field->name == NAME);                                               \
    this->FIELD = field->data_as<decltype(FIELD)>();                           \
    field++;

/// Optional field.
#define FIELD_OPT(NAME, FIELD)                                                 \
    if (field->name == NAME) {                                                 \
        this->FIELD = field->data_as<decltype(FIELD)::value_type>();           \
        field++;                                                               \
    } else {                                                                   \
        this->FIELD = std::nullopt;                                            \
    }

/// List of fields.
#define FIELD_VEC(FIRST, FIELD)                                                \
    while (field->name == FIRST) {                                             \
        this->FIELD.push_back(decltype(FIELD)::value_type(field));             \
    }

#define FIELD_VEC_TRIVIAL(FIRST, FIELD)                                        \
    while (field->name == FIRST) {                                             \
        this->FIELD.push_back(field->data_as<decltype(FIELD)::value_type>());  \
        field++;                                                               \
    }
