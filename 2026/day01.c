#include "io.h"

#define MAX_ID 999

int64_t Part1(int16_t *count) {
  int16_t idx[3] = {-1, -1, -1};

  for (int i = 0; i < MAX_ID + 1; i++) {
    if (idx[2] == -1 || count[i] > count[idx[2]]) {
      idx[2] = i;
      if (idx[1] == -1 || count[i] > count[idx[1]]) {
        idx[2] = idx[1];
        idx[1] = i;
        if (idx[0] == -1 || count[i] > count[idx[0]]) {
          idx[1] = idx[0];
          idx[0] = i;
        }
      }
    }
  }

  return (int64_t)idx[0] * (int64_t)idx[1] * (int64_t)idx[2];
}

int64_t Part2(int16_t *count) {
  int16_t idx[3] = {-1, -1, -1};

  for (int i = 0; i < MAX_ID + 1; i++) {
    if (count[i] == 0) {
      continue;
    }

    if (idx[2] == -1 || count[i] < count[idx[2]]) {
      idx[2] = i;
      if (idx[1] == -1 || count[i] < count[idx[1]]) {
        idx[2] = idx[1];
        idx[1] = i;
        if (idx[0] == -1 || count[i] < count[idx[0]]) {
          idx[1] = idx[0];
          idx[0] = i;
        }
      }
    }
  }

  return (int64_t)idx[0] * (int64_t)idx[1] * (int64_t)idx[2];
}

int main(int argc, char **argv) {
  auto buffer = ReadInput(argc, argv);
  auto lines = LinesFromString(buffer);
  auto numbers = LinesToIntSlice(lines);

  int16_t count[MAX_ID + 1] = {0};
  for (size_t i = 0; i < numbers.count; i++) {
    count[numbers.data[i]] += 1;
  }

  printf("PART 1 = %lld\n", Part1(count));
  printf("PART 2 = %lld\n", Part2(count));

  LinesDestroy(lines);
  IntSliceDestroy(numbers);

  return 0;
}
