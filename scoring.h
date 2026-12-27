#ifndef SCORING_H
#define SCORING_H

#include "common.h"

/* Points for a chain of the given length: 4 -> 100, 5 -> 150, 6+ -> 200,
   anything shorter -> 0. */
int chainPoints(int len);

/* Call right after a piece was placed at (row, col). Looks at the 4 lines
   through that piece (horizontal, vertical, both diagonals), measures the
   chain it belongs to in each line and returns the total points earned by
   this move. The FULL chain value is returned (not the difference). */
int scoreMove(char board[ROWS][COLS], int row, int col);

#endif
