#pragma once

#include <NEMain.h>
#include <stdint.h>

void vectorToString(char *out, const char *prefix, int32_t v[3]) {
  // snprintf(out, 32, "%s{%.2f;%.2f;%.2f}", prefix, v[0], v[1], v[2]);
  snprintf(out, 32, "%s{%.2f;%.2f;%.2f}", prefix, f32tofloat(v[0]), f32tofloat(v[1]), f32tofloat(v[2]));
}

void touchPositionToString(char *out, const char *prefix, touchPosition t) {
  // snprintf(out, 32, "%s{%.2f;%.2f;%.2f}", prefix, v[0], v[1], v[2]);
  snprintf(out, 32, "%sx=%d y=%d", prefix, t.px, t.py);
}
