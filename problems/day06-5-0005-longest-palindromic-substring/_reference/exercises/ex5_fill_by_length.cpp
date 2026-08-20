// Exercise 5-5  --  the fill order, and the first table you build yourself
//
// Third and last DP question: in what order may the cells be filled?
//
// The rule is mechanical. isPal[i][j] reads isPal[i+1][j-1], a substring two
// characters shorter, so every cell must be filled AFTER the shorter cells.
// Looping over the length from 1 upwards guarantees exactly that:
//
//   for len = 1 .. n:
//       for i = 0 .. n-len:              j = i + len - 1
//           fill isPal[i][j] with exercise 4's rule, reading isPal[i+1][j-1]
//
// A plain `for i` / `for j` double loop in the natural increasing order would
// read isPal[i+1][j-1] before row i+1 exists, which is why it does not work
// here. (Looping i DOWNWARDS and j upwards also works, for the same reason:
// row i+1 is then already complete. Either order is fine; pick one and be able
// to say why it is legal.)
//
// The exercise counts every palindromic substring instead of returning the longest
// one, so the table itself is what gets tested rather than the answer format.
// "aaa" has 6: three single chars, "aa" twice, "aaa" once.
//
// TIPS
//   vector<vector<bool>> isPal(n, vector<bool>(n, false));
//       n rows, each a fresh vector<bool> of n falses. Same two-argument
//       constructor as vector<string> b(n, string(n, '.')) in exercise 51-1.
//   int j = i + len - 1;
//   isPal[i][j] = ...;                   assignment, do not forget the semicolon
//   if (isPal[i][j]) ++total;
//   Name the counter `total`, not `count`: `count` collides with std::count and
//   turns a simple mistake into an unreadable error message.
//   An empty string must return 0, and the loops already do that for n == 0.

#include "check.h"

// Task: how many substrings of s (counted by position, so equal-looking ones at
// different places count separately) are palindromes?
//   "abc"  -> 3
//   "aaa"  -> 6
//   "babad" -> 7    5 single chars + "bab" + "aba"
int countPalindromicSubstrings(const string& s) {
    // TODO: build the table by increasing length, counting the true cells
    // >>>
    int n = (int)s.size();
    vector<vector<bool>> isPal(n, vector<bool>(n, false));
    int total = 0;
    for (int len = 1; len <= n; ++len) {
        for (int i = 0; i + len - 1 < n; ++i) {
            int j = i + len - 1;
            if (s[i] != s[j]) {
                isPal[i][j] = false;
            } else if (len < 3) {
                isPal[i][j] = true;
            } else {
                isPal[i][j] = isPal[i + 1][j - 1];
            }
            if (isPal[i][j]) ++total;
        }
    }
    return total;
    // <<<
    // STUB: return -1;
}

int main() {
    EXPECT_EQ(countPalindromicSubstrings("abc"), 3);
    EXPECT_EQ(countPalindromicSubstrings("aaa"), 6);
    EXPECT_EQ(countPalindromicSubstrings("a"), 1);
    EXPECT_EQ(countPalindromicSubstrings("babad"), 7);
    EXPECT_EQ(countPalindromicSubstrings("cbbd"), 5);
    EXPECT_EQ(countPalindromicSubstrings("abba"), 6);
    EXPECT_EQ(countPalindromicSubstrings("aaaa"), 10);
    EXPECT_EQ(countPalindromicSubstrings(""), 0);
    CHECK_REPORT();
}
