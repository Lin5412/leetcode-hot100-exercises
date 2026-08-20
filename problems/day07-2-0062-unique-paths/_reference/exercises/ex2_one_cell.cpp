// Exercise 62-2  --  where one cell's value comes from
//
// Same question as #5 exercise 4, one dimension up. The robot arrives at (i, j)
// on its last move either from above (i-1, j) or from the left (i, j-1). Those
// two sets of routes are disjoint and cover everything, so
//
//     paths[i][j] = paths[i-1][j] + paths[i][j-1]
//
// and on the two edges one of those predecessors is off the grid, which is the
// boundary case exercise 1 filled in: value 1.
//
// The function below receives the two neighbouring values instead of reading a
// table, so this exercise is purely "state the rule". In the real solution the two
// arguments become dp[i-1][j] and dp[i][j-1].
//
// TIPS
//   Handle the boundary FIRST, then the sum. A cell on row 0 or column 0 must
//   never look at its neighbours, because at least one of them does not exist.
//   No STL, no container.

#include "check.h"

// Task: the number of paths reaching (i, j), given the counts of the cell above
// and of the cell to the left.
//   cellPaths(2, 3, 10, 6) -> 16
//   cellPaths(0, 5, 99, 99) -> 1     top row, the arguments are meaningless
int cellPaths(int i, int j, int fromUp, int fromLeft) {
    // TODO: boundary first, then the sum of the two predecessors
    // >>>
    if (i == 0 || j == 0) return 1;
    return fromUp + fromLeft;
    // <<<
    // STUB: return -1;
}

int main() {
    EXPECT_EQ(cellPaths(1, 1, 1, 1), 2);
    EXPECT_EQ(cellPaths(2, 3, 10, 6), 16);
    EXPECT_EQ(cellPaths(1, 2, 1, 2), 3);
    EXPECT_EQ(cellPaths(0, 0, 99, 99), 1);
    EXPECT_EQ(cellPaths(0, 5, 99, 99), 1);
    EXPECT_EQ(cellPaths(4, 0, 99, 99), 1);
    EXPECT_EQ(cellPaths(2, 2, 3, 3), 6);
    CHECK_REPORT();
}
