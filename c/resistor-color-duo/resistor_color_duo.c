#include "resistor_color_duo.h"
#include <stdint.h>

uint16_t color_code(resistor_band_t colors[]) {
  if (sizeof(&colors) == 0) {
    return 0;
  }
  int size = sizeof(&colors) / sizeof(colors[0]);
  if (size >= 2) {
    return colors[0] * 10 + colors[1];
  } else {
    return colors[0];
  }

  return colors[0];
}
