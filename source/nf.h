#pragma once

#include <cstdio>
#include <nf_lib.h>
#include <string>

#define DEBUG 1

namespace nf {
  inline void write_text(int row, const char *s) {
#if DEBUG
    NF_WriteText(1, 0, 1, row, s);
    NF_UpdateTextLayers();
#endif
  }

  inline void write_text(int row, const std::string &s) {
    write_text(row, s.c_str());
  }

  inline void write_text(int row, int x) {
    char s[32] = {0};
    snprintf(s, 32, "%d", x);
    write_text(row, s);
  }

} // namespace nf
