// Exercise 72-4  --  filling the whole table, on a cheaper variant
//
// This is the first time you write a two-string DP end to end, so the
// rules are changed slightly on purpose: in this exercise REPLACE does not exist.
// Only insertions and deletions are allowed. Everything else stays: the same
// (m+1) x (n+1) table from exercise 2, the same borders, the same reasoning about
// the last character.
//
//     equal last characters -> dp[i-1][j-1]          still free
//     otherwise             -> 1 + min(dp[i-1][j], dp[i][j-1])
//
// i.e. exercise 3's rule with the diagonal candidate struck out of the min. ("horse"
// to "ros" costs 3 with replace and 4 without: the replacement of 'h' by 'r' now
// has to be a delete plus an insert.)
//
// The fill order is the usual one: dp[i][j] reads the cells at i-1 and j-1, so
// increasing i in the outer loop and increasing j in the inner loop puts them
// all in place first.
//
// The whole loop nest is the exercise here. Get the bounds right --  i from 1
// to m INCLUSIVE, j from 1 to n INCLUSIVE -- and remember that character i of
// the prefix lives at index i-1 (exercise 1).
//
// TIPS
//   int m = (int)a.size();
//   int n = (int)b.size();
//   vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
//   dp[i][0] = i;  dp[0][j] = j;
//   if (a[i - 1] == b[j - 1]) ... else ...
//   min(x, y)
//   return dp[m][n];        the answer is the bottom-right cell, not dp[0][0]

#include "check.h"

// Task: the minimum number of insertions and deletions turning a into b.
//   indelDistance("horse", "ros") -> 4
//   indelDistance("abc", "abc")   -> 0
int indelDistance(const string& a, const string& b) {
    // TODO: table, borders, then the double loop
    // >>>
    int m = (int)a.size();
    int n = (int)b.size();
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
    for (int i = 0; i <= m; ++i) dp[i][0] = i;
    for (int j = 0; j <= n; ++j) dp[0][j] = j;
    for (int i = 1; i <= m; ++i) {
        for (int j = 1; j <= n; ++j) {
            if (a[i - 1] == b[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1];
            } else {
                dp[i][j] = 1 + min(dp[i - 1][j], dp[i][j - 1]);
            }
        }
    }
    return dp[m][n];
    // <<<
    // STUB: return -1;
}

int main() {
    EXPECT_EQ(indelDistance("horse", "ros"), 4);
    EXPECT_EQ(indelDistance("a", "b"), 2);
    EXPECT_EQ(indelDistance("ab", "ba"), 2);
    EXPECT_EQ(indelDistance("dog", "dot"), 2);
    EXPECT_EQ(indelDistance("kitten", "sitting"), 5);
    EXPECT_EQ(indelDistance("intention", "execution"), 8);
    EXPECT_EQ(indelDistance("abc", "abc"), 0);
    EXPECT_EQ(indelDistance("abc", ""), 3);
    EXPECT_EQ(indelDistance("", "abc"), 3);
    EXPECT_EQ(indelDistance("", ""), 0);
    CHECK_REPORT();
}
