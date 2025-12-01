#include "grains.h"
#include <math.h>
#include <stdint.h>

// Chess board where each square has grains
// 1 = 1, 2 = 2, 3 = 4, 4 = 8
// num on square = 2 ^ i - 1
// total = sum of 2^(i-1) for i = 1 -> 64
// square = 2^j when j = i - 1
// total = sum 2^j for j = 0 -> 64

uint64_t square(uint8_t index) {
  if (index < 0 || index > 64) {
    return 0;
  }
  return (uint64_t)pow(2, index - 1);
}

uint64_t total(void) {
  uint64_t total = 0;
  for (uint8_t i = 1; i <= 64; i++) {
    total += square(i);
  }
  return total;
}
