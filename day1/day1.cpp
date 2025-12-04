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
  int finalAnswerPart1 = 0;
  int finalAnswerPart2 = 0;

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

    int newPos = lockPos + count;

    if (newPos % 100 == 0) {
      // Handles -x00's, 0, and x00's
      ++finalAnswerPart1;
      if (newPos == 0) {
        ++finalAnswerPart2;

      } else if (newPos < 0) {
        finalAnswerPart2 += (-1 * newPos) / 100;
        // Cross one extra time
        if (lockPos != 0) {
          ++finalAnswerPart2;
        }

      } else {
        finalAnswerPart2 += newPos / 100;
      }

    } else if (newPos < 0) {
      // Cross NewPos * -1 / 100 times
      finalAnswerPart2 += (-1 * newPos) / 100;
      // if we we're not at 0 crossed another time
      if (lockPos != 0) {
        ++finalAnswerPart2;
      }
    } else if (newPos > 100) {
      finalAnswerPart2 += newPos / 100;
    }

    // Update the real position
    lockPos = newPos % 100;
    if (lockPos < 0) {
      lockPos += 100;
    }
  }

  printf("AOC 2025 Day1:Part1 Final Answer is: %d\n", finalAnswerPart1);
  printf("AOC 2025 Day1:Part2 Final Answer is: %d\n", finalAnswerPart2);

  return 0;
}
