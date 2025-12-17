#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

bool isValid(char *id);

int main() {
  FILE *input = std::fopen("test.txt", "rb");
  std::fseek(input, 0, SEEK_END);
  long size = std::ftell(input);
  std::fseek(input, 0, SEEK_SET);

  auto buf = new char[size];
  size_t numRead = std::fread(buf, sizeof(char), (size_t)size, input);
  assert(numRead == size);
  std::fclose(input);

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

      if (!isValid(numStr)) {
        sumInvalid += i;
      }
    }
  }

  std::printf("Answer is %llu\n", sumInvalid);

  delete[] buf;
  delete[] numStr;

  return 0;
}

bool isValid(char *id) {
  // One hot encoded for the steps that are valid
  // i.e. if a step of 2 was valid the number would be 0b0000... 0010
  // if a step of 1 was also valid the number would be 0b0000... 0011
  // for an ID to be valid, each valid bit needs to be set
  // i.e. 0b1 << strlen(id) - 1 == validSteps
  uint32_t validSteps = 0x0;

  // Pattern of n repeating numbers
  for (size_t step = 1; step <= (std::strlen(id) / 2); ++step) {
    for (size_t i = 0; i < (std::strlen(id) - step); ++i) {
      if (id[i] != id[i + step]) {
        validSteps |= 0b1 << (step - 1);
        break;
      }
    }
  }

  uint32_t compareT = (0x1 << (strlen(id) / 2)) - 1;

  return validSteps == ((0b1 << (strlen(id) / 2)) - 1);
}
