// Exercise 62-1  --  a 2-D table and its boundary, nothing else
//
// This is the first DP whose state is indexed by two numbers:
//
//     paths[i][j] == the number of ways to reach cell (i, j) from (0, 0)
//
// Before any transition, two mechanical things have to be right: the table has
// to exist with the right shape, and the cells that have NO predecessor have to
// be given their value directly. Those are the boundary (base) cells.
//
// On the top row the robot has only ever moved right, on the leftmost column it
// has only ever moved down. Exactly one route each, so every cell of row 0 and
// of column 0 is 1. Cell (0, 0) is 1 too, and belongs to both.
//
// This exercise stops there: build the table, fill the two edges, leave the rest at
// 0 and return it. Exercise 2 supplies the value of an interior cell.
//
// TIPS
//   vector<vector<int>> dp(m, vector<int>(n, 0));
//       m rows, each a fresh vector<int> of n zeros. Mind the closing brackets
//       and the semicolon: this exact line is the one that most often refuses
//       to compile.
//   dp[i][0] = 1;        i-th row, first column
//   dp[0][j] = 1;        first row, j-th column
//   dp.size() is the number of rows, dp[0].size() the number of columns.

#include "check.h"

// Task: an m x n table of zeros whose first row and first column are all 1.
//   edgeTable(2, 3) -> [[1, 1, 1], [1, 0, 0]]
vector<vector<int>> edgeTable(int m, int n) {
    // TODO: construct the table, then set the two edges
    // >>>
    vector<vector<int>> dp(m, vector<int>(n, 0));
    for (int i = 0; i < m; ++i) dp[i][0] = 1;
    for (int j = 0; j < n; ++j) dp[0][j] = 1;
    return dp;
    // <<<
    // STUB: return {};
}

int main() {
    EXPECT_EQ(edgeTable(1, 1), vector<vector<int>>({{1}}));
    EXPECT_EQ(edgeTable(1, 4), vector<vector<int>>({{1, 1, 1, 1}}));
    EXPECT_EQ(edgeTable(3, 1), vector<vector<int>>({{1}, {1}, {1}}));
    EXPECT_EQ(edgeTable(2, 3), vector<vector<int>>({{1, 1, 1}, {1, 0, 0}}));
    EXPECT_EQ(edgeTable(3, 3), vector<vector<int>>({{1, 1, 1},
                                                    {1, 0, 0},
                                                    {1, 0, 0}}));
    EXPECT_EQ((int)edgeTable(100, 50).size(), 100);
    CHECK_REPORT();
}
