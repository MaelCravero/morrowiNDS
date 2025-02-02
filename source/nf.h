#pragma once

#include <nf_lib.h>

#define DEBUG 1

namespace nf {
inline void write_text(int row, const char* s) {
#if DEBUG
  NF_WriteText(1, 0, 1, row, s);
  NF_UpdateTextLayers();
#endif
}

inline void write_text(int row, const std::string &s) {
  write_text(row, s.c_str());
}

} // namespace nf
