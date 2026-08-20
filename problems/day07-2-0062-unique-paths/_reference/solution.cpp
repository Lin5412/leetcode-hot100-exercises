// 62. Unique Paths
// https://leetcode.com/problems/unique-paths/
//
// Fill in the method body, run `.\tools\run.ps1 62 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.
//
// Exercise 1 builds the table and its edges, exercise 2 gives the rule for an interior
// cell, and the fill order is top to bottom, left to right. The answer is the
// bottom-right cell. Exercise 3's single rolling row is the same algorithm in O(n)
// space and is equally accepted; write the full table first.

#include "check.h"

class Solution {
public:
    int uniquePaths(int m, int n) {
        // TODO: build the table, fill the edges with 1, then the interior
        // >>>
        vector<vector<int>> dp(m, vector<int>(n, 0));
        for (int i = 0; i < m; ++i) dp[i][0] = 1;
        for (int j = 0; j < n; ++j) dp[0][j] = 1;
        for (int i = 1; i < m; ++i) {
            for (int j = 1; j < n; ++j) {
                dp[i][j] = dp[i - 1][j] + dp[i][j - 1];
            }
        }
        return dp[m - 1][n - 1];
        // <<<
        // STUB: return -1;
    }
};

int main() {
    Solution s;

    EXPECT_EQ(s.uniquePaths(1, 1), 1);
    EXPECT_EQ(s.uniquePaths(3, 2), 3);
    EXPECT_EQ(s.uniquePaths(3, 7), 28);
    EXPECT_EQ(s.uniquePaths(7, 3), 28);
    EXPECT_EQ(s.uniquePaths(1, 100), 1);
    EXPECT_EQ(s.uniquePaths(3, 3), 6);
    EXPECT_EQ(s.uniquePaths(10, 10), 48620);
    EXPECT_EQ(s.uniquePaths(16, 16), 155117520);
    CHECK_REPORT();
}
