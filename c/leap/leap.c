#include "leap.h"

// Leap year
// evenly divisble by 4 as long as not divisble by 100
// if evenly divisible by 100 then also by 400

bool leap_year(int year) {
  bool is_leap_year = false;

  if ((year % 100 == 0 && year % 400 == 0) ||
      (year % 4 == 0 && year % 100 != 0)) {
    is_leap_year = true;
  }

  return is_leap_year;
}
