// Exercise 5-1  --  the two string operations this problem needs
//
// A substring is written as a pair of indices [i, j], both ends included, so its
// length is j - i + 1. Everything below sticks to that convention.
//
// TIPS
//   (int)s.size()              length of the string, cast because size() is unsigned
//   s[i]                       the char at index i
//   s.substr(pos, count)       a NEW string: `count` chars starting at `pos`
//                              s.substr(1, 3) on "abcde" is "bcd"
//                              the second argument is a LENGTH, not an end index
//   string("abc")              how the expected values below are written; a bare
//                              "abc" is a const char*, not a string
//
// A palindrome reads the same both ways. Checking that with two indices walking
// towards each other is the two-pointer pattern in its simplest form:
//   while (left < right) { if (s[left] != s[right]) return false; ++left; --right; }

#include "check.h"

// Task 1: is s[i..j] (both ends included) a palindrome?
//   isPalindromeRange("babad", 0, 2) -> true    ("bab")
//   isPalindromeRange("babad", 0, 1) -> false   ("ba")
//   A single character, i == j, is a palindrome.
bool isPalindromeRange(const string& s, int i, int j) {
    // TODO: walk the two ends towards each other
    // >>>
    while (i < j) {
        if (s[i] != s[j]) return false;
        ++i;
        --j;
    }
    return true;
    // <<<
    // STUB: return false;
}

// Task 2: return the substring s[i..j], both ends included.
//   cut("babad", 1, 3) -> "aba"
string cut(const string& s, int i, int j) {
    // TODO: one substr call, mind the second argument
    // >>>
    return s.substr(i, j - i + 1);
    // <<<
    // STUB: return "";
}

int main() {
    EXPECT_TRUE(isPalindromeRange("babad", 0, 2));
    EXPECT_TRUE(isPalindromeRange("babad", 1, 3));
    EXPECT_FALSE(isPalindromeRange("babad", 0, 1));
    EXPECT_FALSE(isPalindromeRange("babad", 0, 4));
    EXPECT_TRUE(isPalindromeRange("babad", 4, 4));
    EXPECT_TRUE(isPalindromeRange("aaaa", 0, 3));
    EXPECT_TRUE(isPalindromeRange("cbbd", 1, 2));

    EXPECT_EQ(cut("babad", 1, 3), string("aba"));
    EXPECT_EQ(cut("babad", 0, 0), string("b"));
    EXPECT_EQ(cut("babad", 0, 4), string("babad"));
    EXPECT_EQ(cut("cbbd", 1, 2), string("bb"));
    CHECK_REPORT();
}
