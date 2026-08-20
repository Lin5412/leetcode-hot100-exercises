// 76. Minimum Window Substring
// https://leetcode.com/problems/minimum-window-substring/
//
// Fill in the method body, run `.\tools\run.ps1 76 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.
//
// Exercise 4's shrink template, with exercise 3's `formed` counter as the validity
// test and exercise 2's bookkeeping for the output:
//
//   need[c], required   built from t once; required is the number of distinct
//                       characters in t
//   have[c], formed     the window's counts and how many kinds are satisfied
//   the window is valid exactly when formed == required
//   remember bestLen and bestStart, not the substring, and cut it out only at
//   the very end with s.substr(bestStart, bestLen)

#include "check.h"

class Solution {
public:
    string minWindow(string s, string t) {
        // TODO: expand right, squeeze left while formed == required, record the
        // shortest window as a (start, length) pair
        return "";
    }
};

int main() {
    Solution s;
    EXPECT_EQ(s.minWindow("ADOBECODEBANC", "ABC"), string("BANC"));
    EXPECT_EQ(s.minWindow("a", "a"), string("a"));
    EXPECT_EQ(s.minWindow("a", "aa"), string(""));
    EXPECT_EQ(s.minWindow("aa", "aa"), string("aa"));
    EXPECT_EQ(s.minWindow("ab", "b"), string("b"));
    EXPECT_EQ(s.minWindow("bba", "ab"), string("ba"));
    EXPECT_EQ(s.minWindow("xyz", "w"), string(""));
    EXPECT_EQ(s.minWindow("cabwefgewcwaefgcf", "cae"), string("cwae"));
    EXPECT_EQ(s.minWindow("aaaaaaaaaaaabbbbbcdd", "abcdd"), string("abbbbbcdd"));
    EXPECT_EQ(s.minWindow("ADOBECODEBANC", "ABBC"), string("BECODEBA"));
    CHECK_REPORT();
}
