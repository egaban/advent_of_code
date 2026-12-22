#include "io.h"

#include <string.h>

enum Colors {
  kR = 0,
  kO,
  kY,
  kG,
  kB,
  kV,
};

int CharToColor(const char c) {
  switch (c) {
  case 'r':
    return kR;
  case 'o':
    return kO;
  case 'y':
    return kY;
  case 'g':
    return kG;
  case 'b':
    return kB;
  case 'v':
    return kV;
  default:
    fprintf(stderr, "Invalid instructio %c\n", c);
    exit(1);
  }
}

int32_t Part1(const char *instructions) {
  int32_t result = 0;
  auto currentColor = kR;

  for (int i = 0; instructions[i] != '\0'; i++) {
    auto nextColor = CharToColor(instructions[i]);
    auto diff = nextColor - currentColor;
    if (diff <= 0) {
      diff += 6;
    }
    result += diff;
    currentColor = nextColor;
  }

  return result;
}

int32_t Part2(const char *instructions) {
  int32_t result = 0;
  int16_t count[kV + 1] = {0};

  for (int i = 0; instructions[i] != '\0'; i++) {
    auto color = CharToColor(instructions[i]);
    count[color] += 1;
  }

  auto currentColor = kR;
  result += 6 * count[0];
  for (int i = 5; i > 0; i--) {
    if (count[i] > 0) {
      auto diff = i - currentColor;
      if (diff < 0) {
        diff += 6;
      }
      result += diff;
      currentColor = i;
      count[i] -= 1;
    }
    result += 6 * count[i];
  }

  return result;
}

int main(int argc, char **argv) {
  auto instructions = ReadInput(argc, argv);

  printf("Part 1 = %d\n", Part1(instructions));
  printf("Part 2 = %d\n", Part2(instructions));

  free(instructions);
  return 0;
}
