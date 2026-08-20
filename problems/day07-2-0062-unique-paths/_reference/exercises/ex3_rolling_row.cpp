// Exercise 62-3  --  the fill order, and one row instead of a whole table
//
// The order question again: paths[i][j] reads the cell above and the cell to
// the left, so both must already be final. Scanning rows top to bottom and,
// inside a row, columns left to right does exactly that. (Column by column
// would work too, for the same reason. What never works is filling a cell
// before one of the two cells it reads.)
//
// Once the order is fixed, notice that row i only ever reads row i-1. Nothing
// older is used, so a single vector<int> can be reused for every row -- the same
// "throw the array away" move as #70 exercise 4, one dimension up. Update it left
// to right:
//
//     row[j] += row[j - 1];
//
// Read that line carefully, because it is the whole exercise. At the moment it
// runs, row[j] still holds the value of the row ABOVE (nobody has touched it in
// this pass yet) and row[j-1] already holds the value of the CURRENT row (it was
// updated one step ago). So the single line adds exactly the two terms of exercise
// 2's rule. Here going left to right is what makes it correct, and #118 exercise 3
// needed the opposite direction -- always ask which of the cells you read has to
// be old and which has to be new.
//
// The row starts as all 1s, which is row 0 of the table (exercise 1's top edge),
// and entry 0 stays 1 forever (the left edge), so the loop starts at j = 1.
//
// TIPS
//   vector<int> row(n, 1);              row 0 of the table, all ones
//   for (int i = 1; i < m; ++i)         one pass per remaining row
//   for (int j = 1; j < n; ++j)         entry 0 is already correct
//   row[j] += row[j - 1];
//   Return the vector itself; the answer to the real problem would be its last
//   entry.

#include "check.h"

// Task: return the whole bottom row of the path-count table for an m x n grid,
// i.e. entry j is the number of paths from (0, 0) to (m-1, j).
//   lastRow(3, 3) -> [1, 3, 6]
//   lastRow(1, 4) -> [1, 1, 1, 1]
vector<int> lastRow(int m, int n) {
    // TODO: start from all ones and sweep the row once per remaining grid row
    // >>>
    vector<int> row(n, 1);
    for (int i = 1; i < m; ++i) {
        for (int j = 1; j < n; ++j) {
            row[j] += row[j - 1];
        }
    }
    return row;
    // <<<
    // STUB: return {};
}

int main() {
    EXPECT_EQ(lastRow(1, 1), vector<int>({1}));
    EXPECT_EQ(lastRow(1, 4), vector<int>({1, 1, 1, 1}));
    EXPECT_EQ(lastRow(4, 1), vector<int>({1}));
    EXPECT_EQ(lastRow(2, 3), vector<int>({1, 2, 3}));
    EXPECT_EQ(lastRow(3, 3), vector<int>({1, 3, 6}));
    EXPECT_EQ(lastRow(3, 7), vector<int>({1, 3, 6, 10, 15, 21, 28}));
    CHECK_REPORT();
}
