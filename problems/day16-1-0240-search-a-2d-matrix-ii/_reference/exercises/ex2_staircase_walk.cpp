// Exercise 240-2  --  the staircase walk itself
//
// Start at the top-right cell and repeat exercise 1's decision until you either
// land on the target or step off the matrix:
//
//   r = 0, c = last column
//   while r is still a valid row and c is still a valid column:
//       look at matrix[r][c]        <-- count this look
//       if it equals target:   stop, found
//       if it is bigger:       --c   (drop this column)
//       else:                  ++r   (drop this row)
//   stop, not found
//
// The loop condition needs BOTH tests: r < rows keeps you from walking off the
// bottom, c >= 0 keeps you from walking off the left edge. Forget either one
// and you read out of bounds instead of returning "not found".
//
// TIPS
//   Counting the looked-at cells instead of returning true/false keeps this
//   exercise about the walk. The real problem replaces the counter with a
//   `return true;` / `return false;`.
//   int rows = (int)matrix.size();
//   int c = (int)matrix[0].size() - 1;
//   while (r < rows && c >= 0) { ... }
//   Count the cell you find the target on as well, then stop.

#include "check.h"

// Task: how many cells does the staircase walk look at, on a matrix sorted the
// way problem 240 describes? Count the matching cell too, and stop there. If
// the target is absent, count every cell looked at before leaving the matrix.
int visitedCells(const vector<vector<int>>& matrix, int target) {
    // TODO: run the walk above and count the looks
    // >>>
    int rows = (int)matrix.size();
    int r = 0;
    int c = (int)matrix[0].size() - 1;
    int looks = 0;
    while (r < rows && c >= 0) {
        ++looks;
        if (matrix[r][c] == target) break;
        if (matrix[r][c] > target) {
            --c;
        } else {
            ++r;
        }
    }
    return looks;
    // <<<
    // STUB: return -1;
}

int main() {
    vector<vector<int>> m = {{1, 4, 7, 11, 15}, {2, 5, 8, 12, 19},
                             {3, 6, 9, 16, 22}, {10, 13, 14, 17, 24},
                             {18, 21, 23, 26, 30}};
    // 15 > 5, 11 > 5, 7 > 5, 4 < 5, then down onto the 5 itself.
    EXPECT_EQ(visitedCells(m, 5), 5);
    // 15, 11, 7, 4, 1 -- four steps left and then a hit.
    EXPECT_EQ(visitedCells(m, 1), 5);
    // 15, 19, 22, 24, 30 -- four steps down and then a hit.
    EXPECT_EQ(visitedCells(m, 30), 5);
    // 15, 19, 22, 16, 17, 26, 23, 21, 18, then off the bottom.
    EXPECT_EQ(visitedCells(m, 20), 9);
    // Bigger than everything: straight down the last column and out.
    EXPECT_EQ(visitedCells(m, 100), 5);
    // Smaller than everything: straight along the first row and out.
    EXPECT_EQ(visitedCells(m, -5), 5);

    vector<vector<int>> one = {{7}};
    EXPECT_EQ(visitedCells(one, 7), 1);
    EXPECT_EQ(visitedCells(one, 8), 1);
    CHECK_REPORT();
}
