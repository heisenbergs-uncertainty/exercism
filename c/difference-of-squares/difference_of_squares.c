#include "difference_of_squares.h"
#include <math.h>

unsigned int sum_of_squares(unsigned int N) {
  if (N < 0 || N > 2147483647) {
    return 0;
  };

  unsigned int sum = 0;

  for (unsigned int i = 1; i <= N; i++) {
    sum += (unsigned int)pow(i, 2);
  }

  return sum;
}

unsigned int square_of_sum(unsigned int N) {
  if (N < 0 || N > 2147483647) {
    return 0;
  }

  unsigned int sum = 0;

  for (unsigned int i = 1; i <= N; i++) {
    sum += i;
  }
  return (unsigned int)pow(sum, 2);
}

unsigned int difference_of_squares(unsigned int N) {
  if (N < 0 || N > 2147483647) {
    return 0;
  }

  return (square_of_sum(N) - sum_of_squares(N));
}
