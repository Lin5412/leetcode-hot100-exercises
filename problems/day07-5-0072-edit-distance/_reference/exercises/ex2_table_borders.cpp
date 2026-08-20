// Exercise 72-2  --  the shape of the table and the two borders
//
// With the convention from exercise 1, the boundary answers itself. Turning the
// empty string into a prefix of length j needs j insertions and nothing cheaper
// exists; turning a prefix of length i into the empty string needs i deletions.
// So
//
//     dp[i][0] = i        row header:    delete everything
//     dp[0][j] = j        column header: insert everything
//     dp[0][0] = 0        both empty, nothing to do
//
// and every other cell will be computed from its three neighbours in exercise 3.
// This exercise builds the (m+1) x (n+1) table, writes those two borders and leaves
// the interior at 0.
//
// Getting the +1 into BOTH dimensions is the point. A table sized m x n instead
// of (m+1) x (n+1) is the classic way to lose this problem: it compiles, it runs,
// and the answer is wrong on every input whose first characters differ.
//
// TIPS
//   vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
//   dp[i][0] = i;
//   dp[0][j] = j;
//   Loops run to <= m and <= n here, not < m and < n.

#include "check.h"

// Task: an (m+1) x (n+1) table of zeros whose first column counts down the rows
// and whose first row counts across the columns.
//   borderTable(2, 3) -> [[0, 1, 2, 3], [1, 0, 0, 0], [2, 0, 0, 0]]
vector<vector<int>> borderTable(int m, int n) {
    // TODO: construct with both dimensions one bigger, then write the borders
    // >>>
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
    for (int i = 0; i <= m; ++i) dp[i][0] = i;
    for (int j = 0; j <= n; ++j) dp[0][j] = j;
    return dp;
    // <<<
    // STUB: return {};
}

int main() {
    EXPECT_EQ(borderTable(1, 1), vector<vector<int>>({{0, 1}, {1, 0}}));
    EXPECT_EQ(borderTable(2, 3), vector<vector<int>>({{0, 1, 2, 3},
                                                      {1, 0, 0, 0},
                                                      {2, 0, 0, 0}}));
    EXPECT_EQ(borderTable(3, 1), vector<vector<int>>({{0, 1},
                                                      {1, 0},
                                                      {2, 0},
                                                      {3, 0}}));
    EXPECT_EQ(borderTable(0, 4), vector<vector<int>>({{0, 1, 2, 3, 4}}));
    EXPECT_EQ(borderTable(0, 0), vector<vector<int>>({{0}}));
    EXPECT_EQ((int)borderTable(500, 500).size(), 501);
    CHECK_REPORT();
}
