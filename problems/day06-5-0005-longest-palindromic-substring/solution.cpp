// 5. Longest Palindromic Substring
// https://leetcode.com/problems/longest-palindromic-substring/
//
// Fill in the method body, run `.\tools\run.ps1 5 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.
//
// This is exercise 5's table with exercise 3's answer extraction folded into the same
// loop, plus one substr at the end. Exercise 2's centre expansion solves the
// problem too, in O(1) extra space; either version is accepted. Write the DP one
// first, this is the day you learn DP.
//
// Several answers can tie in length ("babad" allows "bab" and "aba"), and
// LeetCode accepts any of them. The assertions below therefore check the exact
// string only when it is unique, and the length otherwise.

#include "check.h"

class Solution {
public:
    string longestPalindrome(string s) {
        // TODO: fill the table by increasing length, tracking the best (start, len)
        return "";
    }
};

int main() {
    Solution s;

    EXPECT_EQ(s.longestPalindrome("cbbd"), string("bb"));
    EXPECT_EQ(s.longestPalindrome("a"), string("a"));
    EXPECT_EQ(s.longestPalindrome("aaaa"), string("aaaa"));
    EXPECT_EQ(s.longestPalindrome("forgeeksskeegfor"), string("geeksskeeg"));
    EXPECT_EQ(s.longestPalindrome("abacdfgdcaba"), string("aba"));

    // Ties: only the length is fixed.
    EXPECT_EQ((int)s.longestPalindrome("babad").size(), 3);
    EXPECT_EQ((int)s.longestPalindrome("ac").size(), 1);
    EXPECT_EQ((int)s.longestPalindrome("abcda").size(), 1);
    CHECK_REPORT();
}
