// 64. Minimum Path Sum
// https://leetcode.com/problems/minimum-path-sum/
//
// Fill in the method body, run `.\tools\run.ps1 64 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.
//
// Same skeleton as #62: build the table, fill the edges, sweep the interior top
// to bottom and left to right, return the bottom-right cell. The two changes are
// that the edges are running sums (exercise 1) and that the transition takes a min
// instead of a sum (exercise 2).
//
// `grid` arrives as a non-const reference, so the tests below must pass a named
// variable -- a braced literal would be a temporary and would not bind.

#include "check.h"

class Solution {
public:
    int minPathSum(vector<vector<int>>& grid) {
        // TODO: edges as running sums, then value + min(up, left)
        // >>>
        int m = (int)grid.size();
        int n = (int)grid[0].size();
        vector<vector<int>> dp(m, vector<int>(n, 0));
        dp[0][0] = grid[0][0];
        for (int j = 1; j < n; ++j) dp[0][j] = dp[0][j - 1] + grid[0][j];
        for (int i = 1; i < m; ++i) dp[i][0] = dp[i - 1][0] + grid[i][0];
        for (int i = 1; i < m; ++i) {
            for (int j = 1; j < n; ++j) {
                dp[i][j] = grid[i][j] + min(dp[i - 1][j], dp[i][j - 1]);
            }
        }
        return dp[m - 1][n - 1];
        // <<<
        // STUB: return -1;
    }
};

int main() {
    Solution s;

    vector<vector<int>> g1 = {{1, 3, 1}, {1, 5, 1}, {4, 2, 1}};
    EXPECT_EQ(s.minPathSum(g1), 7);

    vector<vector<int>> g2 = {{1, 2, 3}, {4, 5, 6}};
    EXPECT_EQ(s.minPathSum(g2), 12);

    vector<vector<int>> g3 = {{5}};
    EXPECT_EQ(s.minPathSum(g3), 5);

    vector<vector<int>> g4 = {{1, 2, 3, 4}};
    EXPECT_EQ(s.minPathSum(g4), 10);

    vector<vector<int>> g5 = {{1}, {2}, {3}, {4}};
    EXPECT_EQ(s.minPathSum(g5), 10);

    vector<vector<int>> g6 = {{1, 9}, {1, 1}};
    EXPECT_EQ(s.minPathSum(g6), 3);

    vector<vector<int>> g7 = {{0, 0, 0}, {0, 0, 0}};
    EXPECT_EQ(s.minPathSum(g7), 0);
    CHECK_REPORT();
}
