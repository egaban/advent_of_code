#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "slices.h"

typedef struct {
  char **data;
  size_t count;
} Lines;

static inline void LinesDestroy(Lines lines) {
  if (lines.data != nullptr) {
    free(lines.data[0]);
    free(lines.data);
  }
}

static inline IntSlice LinesToIntSlice(Lines lines) {
  int64_t *data = malloc(sizeof(*data) * lines.count);

  for (size_t i = 0; i < lines.count; i++) {
    data[i] = atoll(lines.data[i]);
  }

  return (IntSlice){
      .data = data,
      .count = lines.count,
  };
}

static inline FILE *OpenInput(int argc, char **argv) {
  const char *filename = AOC_INPUT_PATH;
  if (argc > 1) {
    if (strcmp(argv[1], "--example") == 0) {
      filename = AOC_EXAMPLE_PATH;
      printf("Using example file %s\n", filename);
    } else {
      fprintf(stderr, "Unknown argument %s. Supported:\n --example\n", argv[1]);
    }
  }

  auto result = fopen(filename, "r");
  if (result == nullptr) {
    fprintf(stderr, "Failed to open file %s\n", filename);
    exit(1);
  }
  return result;
}

static inline char *ReadInput(int argc, char **argv) {
  auto fp = OpenInput(argc, argv);

  fseek(fp, 0, SEEK_END);
  auto size = ftell(fp);
  if (size < 0) {
    fprintf(stderr, "ftell < 0\n");
    fclose(fp);
    exit(1);
  }
  rewind(fp);

  char *buffer = malloc(sizeof(char) * (size + 1));
  if (buffer == nullptr) {
    fprintf(stderr, "Failed to allocate memory\n");
    exit(1);
  }

  auto read = fread(buffer, 1, size, fp);
  if (read > 0 && buffer[read - 1] == '\n') {
    buffer[read - 1] = '\0';
  }
  buffer[read] = '\0';

  fclose(fp);
  return buffer;
}

static inline Lines LinesFromString(char *buffer) {
  size_t num_lines = 0;

  size_t len;
  for (len = 0; buffer[len] != '\0'; len++) {
    if (buffer[len] == '\n') {
      num_lines += 1;
    }
  }

  if (len > 0 && buffer[len - 1] != '\n') {
    num_lines += 1;
  }

  char **result = malloc(sizeof(*result) * (num_lines + 1));
  result[0] = buffer;
  size_t current_line = 1;

  for (size_t i = 0; buffer[i] != '\0'; i++) {
    if (buffer[i] == '\n') {
      buffer[i] = '\0';
      result[current_line] = buffer + (i + 1);
      current_line += 1;
    }
  }

  return (Lines){
      .data = result,
      .count = num_lines,
  };
}
