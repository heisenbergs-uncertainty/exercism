#include "darts.h"
#include <math.h>

uint8_t score(coordinate_t coords) {
  float hyperbole = sqrtf(powf(coords.x, 2) + pow(coords.y, 2));

  if (hyperbole > 10.0F) {
    return 0;
  } else if (hyperbole > 5.0F) {
    return 1;
  } else if (hyperbole > 1.0F) {
    return 5;
  } else {
    return 10;
  }
}
