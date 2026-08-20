// 1143. Longest Common Subsequence
// https://leetcode.com/problems/longest-common-subsequence/
//
// Fill in the method body, run `.\tools\run.ps1 1143 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.

#include "check.h"

class Solution {
public:
    int longestCommonSubsequence(string text1, string text2) {
        // TODO: build the (n+1) x (m+1) table with exercise 2's rule, answer is the
        // bottom-right cell
        // >>>
        int n = (int)text1.size();
        int m = (int)text2.size();
        vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
        for (int i = 1; i <= n; ++i) {
            for (int j = 1; j <= m; ++j) {
                if (text1[i - 1] == text2[j - 1]) {
                    dp[i][j] = dp[i - 1][j - 1] + 1;
                } else {
                    dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
                }
            }
        }
        return dp[n][m];
        // <<<
        // STUB: return -1;
    }
};

int main() {
    Solution s;
    EXPECT_EQ(s.longestCommonSubsequence("abcde", "ace"), 3);
    EXPECT_EQ(s.longestCommonSubsequence("abc", "abc"), 3);
    EXPECT_EQ(s.longestCommonSubsequence("abc", "def"), 0);
    EXPECT_EQ(s.longestCommonSubsequence("a", "a"), 1);
    EXPECT_EQ(s.longestCommonSubsequence("aab", "azb"), 2);
    EXPECT_EQ(s.longestCommonSubsequence("bl", "yby"), 1);
    EXPECT_EQ(s.longestCommonSubsequence("abcdefg", "gfedcba"), 1);
    EXPECT_EQ(s.longestCommonSubsequence("oxcpqrsvwf", "shmtulqrypy"), 2);
    EXPECT_EQ(s.longestCommonSubsequence(string(1000, 'a'), string(1000, 'a')),
              1000);
    CHECK_REPORT();
}
