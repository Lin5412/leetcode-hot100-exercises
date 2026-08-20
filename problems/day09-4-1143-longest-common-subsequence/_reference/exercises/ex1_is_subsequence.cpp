// Exercise 1143-1  --  what "subsequence" means, mechanically
//
// A SUBSEQUENCE keeps the order of the characters but may drop any of them, so
// "ace" is a subsequence of "abcde". A SUBSTRING (#5, the palindrome problem)
// must stay contiguous, so "ace" is not a substring of "abcde". The whole of
// #1143 hangs on that difference; get it into your fingers first.
//
// Checking "is a a subsequence of b" needs no DP at all, just two indices that
// walk forward and never go back:
//
//     i walks a, j walks b
//     whenever a[i] == b[j], that character of a is matched, so ++i
//     ++j every step, matched or not
//     a is a subsequence of b exactly when i reaches a.size()
//
// TIPS
//   size_t i = 0;
//   while (i < a.size() && j < b.size()) { ... }
//       compare a size_t against a size_t; mixing int and size() warns.
//   if (a[i] == b[j]) ++i;
//   return i == a.size();
//   An empty a is a subsequence of anything, and the loop above already gives
//   that answer without a special case.

#include "check.h"

// Task: is a a subsequence of b?
//   isSubsequence("ace", "abcde") -> true
//   isSubsequence("aec", "abcde") -> false     order is wrong
//   isSubsequence("abcde", "ace") -> false     a is longer than what b offers
bool isSubsequence(const string& a, const string& b) {
    // TODO: two forward indices, no backtracking
    // >>>
    size_t i = 0;
    size_t j = 0;
    while (i < a.size() && j < b.size()) {
        if (a[i] == b[j]) ++i;
        ++j;
    }
    return i == a.size();
    // <<<
    // STUB: return false;
}

int main() {
    EXPECT_TRUE(isSubsequence("ace", "abcde"));
    EXPECT_TRUE(isSubsequence("abcde", "abcde"));
    EXPECT_TRUE(isSubsequence("", "abcde"));
    EXPECT_TRUE(isSubsequence("bd", "abcde"));
    EXPECT_FALSE(isSubsequence("aec", "abcde"));
    EXPECT_FALSE(isSubsequence("abcde", "ace"));
    EXPECT_FALSE(isSubsequence("a", ""));
    EXPECT_TRUE(isSubsequence("aa", "aXa"));
    EXPECT_FALSE(isSubsequence("aa", "aXb"));
    CHECK_REPORT();
}
