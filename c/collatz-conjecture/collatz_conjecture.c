#include "collatz_conjecture.h"
#include <stdint.h>

int collatz(int start, unsigned int num_steps) {
  if (start == 1) {
    return num_steps;
  }

  if (start % 2 == 0) {
    return collatz(start / 2, num_steps + 1);
  } else {
    return collatz((start * 3) + 1, num_steps + 1);
  }
}
int steps(int start) {
  if (start <= 0) {
    return ERROR_VALUE;
  }

  return collatz(start, 0);
}
