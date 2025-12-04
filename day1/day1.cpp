#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstdlib>

enum class DIR : int8_t {
  LEFT = -1,
  RIGHT = 1,
};

int main() {
  int lockPos = 50;
  int finalAnswer = 0;

  // Read the file -> Disable warning about deprecated fopen, wants to use
  // fopen_s instead
  // NOLINTNEXTLINE
  FILE *input = std::fopen("input.txt", "rb");

  std::fseek(input, 0, SEEK_END);
  long fSize = std::ftell(input);
  std::fseek(input, 0, SEEK_SET);

  auto buf = new char[fSize];
  size_t numRead = std::fread(buf, sizeof(char), fSize, input);
  assert((size_t)fSize == numRead);

  std::fclose(input);

  size_t curPos = 0;
  while (curPos < numRead) {
    // Parse the direction
    DIR dir;
    if (buf[curPos] == 'L') {
      dir = DIR::LEFT;
    } else {
      dir = DIR::RIGHT;
    }
    ++curPos;

    // Get the count and apply direction
    int count = std::atoi(&buf[curPos]);
    count *= (int8_t)dir;

    // Advance position until next line
    while (curPos < numRead && buf[curPos] != '\n') {
      ++curPos;
    };
    ++curPos;

    // Move the lock
    lockPos += count;

    lockPos %= 100;
    if (lockPos < 0) {
      lockPos += 100;
    }

    // Add to answer
    if (lockPos == 0) {
      ++finalAnswer;
    }
  }

  printf("AOC 2025 Day1 Final Answer is: %d\n", finalAnswer);

  return 0;
}
