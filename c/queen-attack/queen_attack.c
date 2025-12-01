#include "queen_attack.h"
#include "stdbool.h"
#include <stdlib.h>

//   0 1 2 3 4 5 6 7
// 0 x
// 1
// 2
// 3
// 4
// 5
// 6
// 7               x
attack_status_t can_attack(position_t queen_1, position_t queen_2) {
  bool isSamePos =
      (queen_1.row == queen_2.row) && (queen_1.column == queen_2.column);

  bool isInBounds = queen_1.row <= 7 && queen_1.column <= 7 &&
                    queen_2.row <= 7 && queen_2.column <= 7;

  if (isSamePos || !isInBounds) {
    return INVALID_POSITION;
  }

  int run = abs(queen_1.row - queen_2.row);
  int rise = abs(queen_1.column - queen_2.column);

  bool isOnDiagonal = run == rise;
  bool isOnSameRow = queen_1.row == queen_2.row;
  bool isOnSameCol = queen_1.column == queen_2.column;

  if (isOnSameRow || isOnSameCol || isOnDiagonal) {
    return CAN_ATTACK;
  }

  return CAN_NOT_ATTACK;
}
