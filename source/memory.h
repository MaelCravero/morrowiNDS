#pragma once

#include <memory>
#include <cstdlib>

// I'm using malloc/realloc to handle variable-sized records in data files, so
// they need to be deleted with free.
struct DeleteWithFree {
  void operator()(void* ptr) {
    free(ptr);
  }
};

template <typename T>
using uptr = std::unique_ptr<T, DeleteWithFree>;
