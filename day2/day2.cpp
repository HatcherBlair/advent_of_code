#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

enum class ValidCode : uint8_t {
  INVALID,
  ODDLEN,
  VALID,
};

ValidCode isValid(char *id);

int main() {
  FILE *input = std::fopen("input.txt", "rb");
  std::fseek(input, 0, SEEK_END);
  long size = std::ftell(input);
  std::fseek(input, 0, SEEK_SET);

  auto buf = new char[size];
  size_t numRead = std::fread(buf, sizeof(char), (size_t)size, input);
  assert(numRead == size);

  auto numStr = new char[1024];
  uint64_t sumInvalid = 0;

  bool done = false;
  char *cur = buf;
  while (!done) {
    // Start of the range
    char *startStr = cur;

    // End of the range
    char *endStr = std::strchr(cur, '-');
    *endStr = '\0';
    ++endStr;

    // Increment cur to be the start of the next string, if it exists
    cur = std::strchr(endStr, ',');
    if (cur == nullptr) {
      done = true;
    } else {
      *cur = '\0';
      ++cur;
    }

    // Loop over the range start -> end
    uint64_t start = std::stoull(startStr);
    uint64_t end = std::stoull(endStr);

    for (uint64_t i = start; i <= end; i++) {
      std::sprintf(numStr, "%llu", i);

      switch (isValid(numStr)) {
      case ValidCode::ODDLEN: {
        /* Increase the number of digits in the number by 1
         *
         * This also skips the first number in the new range
         * i.e. if i was 124 it becomes 1000
         * 1000 is skipped because of the for loop incrementing i
         * that is ok because 10^n  will never be an invalid id
         */
        size_t numLen = std::strlen(numStr);
        i = 1;
        while (numLen > 0) {
          i *= 10;
          --numLen;
        }

        break;
      }

      case ValidCode::INVALID: {
        sumInvalid += i;
        break;
      }

      case ValidCode::VALID:
        break;
      }
    }
  }

  std::printf("Answer is %llu\n", sumInvalid);

  delete[] buf;
  delete[] numStr;

  return 0;
}

ValidCode isValid(char *id) {
  // If number is an odd number of characters, cannot be invalid
  if (std::strlen(id) % 2 != 0) {
    return ValidCode::ODDLEN;
  }

  // Check for char equality on both halves of the string
  size_t len = std::strlen(id) / 2;
  for (int i = 0; i < len; i++) {
    if (id[i] != id[len + i]) {
      return ValidCode::VALID;
    }
  }

  return ValidCode::INVALID;
}
