// Exercise 64-2  --  the transition, with a choice in it
//
// #62 ADDED the two predecessors because it was counting routes. Here we are
// optimising over routes, so the two predecessors are alternatives and the rule
// takes the better one:
//
//     dp[i][j] = grid[i][j] + min(dp[i-1][j], dp[i][j-1])
//
// This is the shape of nearly every optimisation DP: the cost of this cell, plus
// the best of the states that could have led here. Counting problems sum,
// optimisation problems take a min or a max, and that single word is the only
// difference between #62 and #64.
//
// The boundary is the same idea as always: a predecessor that is off the grid is
// not a candidate. The exercise passes a missing neighbour as -1 (all real costs
// are non-negative, so -1 cannot be confused with a real value) and you have to
// drop it from the comparison instead of taking it as a very small number. If
// both are missing, this is cell (0, 0) and the answer is the cell's own value.
//
// TIPS
//   min(a, b)      from <algorithm>, already pulled in by check.h
//   Test the two -1 cases before touching min, otherwise -1 wins the comparison
//   and the whole table comes out wrong by exactly the cells on the edges.

#include "check.h"

// Task: the best cost of reaching a cell, given the cell's own value and the
// best costs of its two predecessors, where -1 means "no such predecessor".
//   cellCost(5, 4, 2)   -> 7      5 + min(4, 2)
//   cellCost(3, -1, 1)  -> 4      top row: only the left neighbour exists
//   cellCost(1, -1, -1) -> 1      the start cell
int cellCost(int value, int up, int left) {
    // TODO: missing predecessors first, then the min
    // >>>
    if (up == -1 && left == -1) return value;
    if (up == -1) return value + left;
    if (left == -1) return value + up;
    return value + min(up, left);
    // <<<
    // STUB: return -1;
}

int main() {
    EXPECT_EQ(cellCost(5, 4, 2), 7);
    EXPECT_EQ(cellCost(1, 7, 8), 8);
    EXPECT_EQ(cellCost(0, 3, 3), 3);
    EXPECT_EQ(cellCost(3, -1, 1), 4);
    EXPECT_EQ(cellCost(2, 1, -1), 3);
    EXPECT_EQ(cellCost(1, -1, -1), 1);
    EXPECT_EQ(cellCost(0, -1, -1), 0);
    EXPECT_EQ(cellCost(6, 2, 9), 8);
    CHECK_REPORT();
}
