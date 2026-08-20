// 72. Edit Distance
// https://leetcode.com/problems/edit-distance/
//
// Fill in the method body, run `.\tools\run.ps1 72 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.
//
// Exercise 4's loop with exercise 3's rule in the body: the difference is the single
// extra candidate `diag` inside the min, which is the replacement.
//
// Either word may be empty, and the borders already cover that: the loops simply
// do not run and dp[m][n] is whichever border value applies.

#include "check.h"

class Solution {
public:
    int minDistance(string word1, string word2) {
        // TODO: (m+1) x (n+1) table, borders, then three candidates per cell
        // >>>
        int m = (int)word1.size();
        int n = (int)word2.size();
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
        for (int i = 0; i <= m; ++i) dp[i][0] = i;
        for (int j = 0; j <= n; ++j) dp[0][j] = j;
        for (int i = 1; i <= m; ++i) {
            for (int j = 1; j <= n; ++j) {
                if (word1[i - 1] == word2[j - 1]) {
                    dp[i][j] = dp[i - 1][j - 1];
                } else {
                    dp[i][j] = 1 + min(dp[i - 1][j - 1],
                                       min(dp[i - 1][j], dp[i][j - 1]));
                }
            }
        }
        return dp[m][n];
        // <<<
        // STUB: return -1;
    }
};

int main() {
    Solution s;

    EXPECT_EQ(s.minDistance("horse", "ros"), 3);
    EXPECT_EQ(s.minDistance("intention", "execution"), 5);
    EXPECT_EQ(s.minDistance("kitten", "sitting"), 3);
    EXPECT_EQ(s.minDistance("sunday", "saturday"), 3);
    EXPECT_EQ(s.minDistance("pale", "bake"), 2);
    EXPECT_EQ(s.minDistance("dog", "dot"), 1);
    EXPECT_EQ(s.minDistance("abc", "abc"), 0);
    EXPECT_EQ(s.minDistance("abc", ""), 3);
    EXPECT_EQ(s.minDistance("", "abc"), 3);
    EXPECT_EQ(s.minDistance("", ""), 0);
    CHECK_REPORT();
}
