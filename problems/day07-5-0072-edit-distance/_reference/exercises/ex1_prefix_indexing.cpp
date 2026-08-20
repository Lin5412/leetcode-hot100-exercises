// Exercise 72-1  --  the index convention, before anything else
//
// Every DP over two strings uses the same state, and it is stated in terms of
// PREFIX LENGTHS, not positions:
//
//     dp[i][j] == the answer for the first i characters of word1
//                 and the first j characters of word2
//
// So i runs from 0 to m (inclusive) and the table has m+1 rows, not m. i = 0 is
// a real, useful state: the empty prefix. That extra row and column is what lets
// the boundary be written down without special cases, and it is also where every
// off-by-one comes from, so this exercise does nothing but nail the convention:
//
//     prefix of length i   is   w[0], w[1], ..., w[i-1]
//     its last character   is   w[i - 1]         NOT w[i]
//
// Say "i is a count, i-1 is an index" out loud once and the rest of the problem
// gets much quieter.
//
// TIPS
//   w.substr(0, i)       the first i characters; i == 0 gives the empty string
//   w[i - 1]             the last character of that prefix
//   string("hor")        how the expected values below are written; a bare
//                        "hor" is a const char*, not a string

#include "check.h"

// Task 1: the prefix of w of length i.
//   prefixOf("horse", 3) -> "hor"
//   prefixOf("horse", 0) -> ""
string prefixOf(const string& w, int i) {
    // TODO: one substr call
    // >>>
    return w.substr(0, i);
    // <<<
    // STUB: return "?";
}

// Task 2: the last character of that prefix. i is at least 1 here.
//   lastCharOfPrefix("horse", 1) -> 'h'
//   lastCharOfPrefix("horse", 5) -> 'e'
char lastCharOfPrefix(const string& w, int i) {
    // TODO: mind the difference between a count and an index
    // >>>
    return w[i - 1];
    // <<<
    // STUB: return '?';
}

int main() {
    EXPECT_EQ(prefixOf("horse", 3), string("hor"));
    EXPECT_EQ(prefixOf("horse", 1), string("h"));
    EXPECT_EQ(prefixOf("horse", 5), string("horse"));
    EXPECT_EQ(prefixOf("ros", 2), string("ro"));
    EXPECT_EQ(prefixOf("horse", 0), string(""));

    EXPECT_EQ(lastCharOfPrefix("horse", 1), 'h');
    EXPECT_EQ(lastCharOfPrefix("horse", 3), 'r');
    EXPECT_EQ(lastCharOfPrefix("horse", 5), 'e');
    EXPECT_EQ(lastCharOfPrefix("ros", 2), 'o');
    CHECK_REPORT();
}
