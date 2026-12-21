#pragma once

#include <stdint.h>
#include <stdlib.h>

typedef struct {
  int64_t *data;
  size_t count;
} IntSlice;

typedef struct {
  double *data;
  size_t count;
} DoubleSlice;

static inline void IntSliceDestroy(IntSlice slice) {
  if (slice.data != nullptr) {
    free(slice.data);
  }
}

static inline void DoubleSliceDestroy(DoubleSlice slice) {
  if (slice.data != nullptr) {
    free(slice.data);
  }
}
