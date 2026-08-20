// Exercise 131-2  --  is this stretch of the string a palindrome?
//
// Two pointers: one at each end of the range, walking towards each other.
//
//   while lo < hi:
//       if s[lo] != s[hi]: return false
//       ++lo
//       --hi
//   return true
//
// The loop condition is `lo < hi`, not `lo <= hi`. When the two meet on the
// same character there is nothing left to compare, and an odd-length palindrome
// always ends that way. A range with lo > hi (empty) and a range with lo == hi
// (one character) are both palindromes, and the loop reports that with no
// special case.
//
// Note that this takes the range as two indices instead of building a
// substring. The caller already has the string; copying a piece of it out just
// to look at it would allocate for nothing.
//
// TIPS
//   s[lo] and s[hi] are chars; compare them with != like any other value.
//   ++lo; --hi;      two separate statements inside the loop body
//   Do not name a variable count / size / min / max / find.
//   Polarity check: if every assertion fails and each result is exactly the
//   opposite of what was expected, you have the true and the false swapped,
//   not a broken loop.

#include "check.h"

// Task: is s[lo..hi] (both ends included) a palindrome?
//   isPal("aab", 0, 1) -> true     "aa"
//   isPal("aab", 0, 2) -> false    "aab"
//   isPal("aab", 1, 2) -> false    "ab"
bool isPal(const string& s, int lo, int hi) {
    // TODO: walk the two pointers towards each other
    // >>>
    while (lo < hi) {
        if (s[lo] != s[hi]) return false;
        ++lo;
        --hi;
    }
    return true;
    // <<<
    // STUB: return false;
}

int main() {
    EXPECT_TRUE(isPal("aab", 0, 0));
    EXPECT_TRUE(isPal("aab", 0, 1));
    EXPECT_FALSE(isPal("aab", 0, 2));
    EXPECT_FALSE(isPal("aab", 1, 2));
    EXPECT_TRUE(isPal("aab", 2, 2));
    EXPECT_TRUE(isPal("racecar", 0, 6));
    EXPECT_TRUE(isPal("racecar", 1, 5));
    EXPECT_FALSE(isPal("racecar", 0, 5));
    EXPECT_TRUE(isPal("abba", 0, 3));
    EXPECT_FALSE(isPal("abca", 0, 3));
    CHECK_REPORT();
}
