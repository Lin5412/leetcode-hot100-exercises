// Exercise 108-1  --  index arithmetic on a closed range [lo, hi]
//
// Binary search (#35) and the tree building here both hand a sub-array to
// a recursive call as two numbers: lo and hi. Two conventions exist and mixing
// them up is the single most common source of off-by-one bugs.
//
//   half open [lo, hi)   hi is one PAST the last index. Empty when lo == hi.
//                        Length is hi - lo.          <- what vector iterators use
//   closed    [lo, hi]   hi IS the last index. Empty when lo > hi.
//                        Length is hi - lo + 1.      <- what this problem uses
//
// Today: closed. So the whole array is [0, n - 1], and the empty range is any
// lo, hi with lo > hi, which is exactly the base case of the recursion.
//
// TIPS
//   lo + (hi - lo) / 2       the middle index, and the form that cannot
//                            overflow. (lo + hi) / 2 is the same number here
//                            but overflows once lo + hi passes 2^31.
//   Integer division truncates, so this picks the LOWER of the two middles when
//   the range has an even length: middleIndex(0, 1) is 0, not 1.

#include "check.h"

// Task 1: how many indices does the closed range [lo, hi] contain?
// An inverted range holds nothing, so return 0, never a negative number.
//   rangeLength(0, 4) -> 5
//   rangeLength(3, 3) -> 1
//   rangeLength(2, 1) -> 0
int rangeLength(int lo, int hi) {
    // TODO: hi - lo + 1, but clamped at 0
    // >>>
    if (lo > hi) return 0;
    return hi - lo + 1;
    // <<<
    // STUB: return -1;
}

// Task 2: the middle index of the closed range [lo, hi], lower one on a tie.
// Assume lo <= hi.
//   middleIndex(0, 4) -> 2
//   middleIndex(0, 1) -> 0
//   middleIndex(3, 4) -> 3
int middleIndex(int lo, int hi) {
    // TODO: one line, use the overflow-safe form
    // >>>
    return lo + (hi - lo) / 2;
    // <<<
    // STUB: return -1;
}

int main() {
    EXPECT_EQ(rangeLength(0, 4), 5);
    EXPECT_EQ(rangeLength(3, 3), 1);
    EXPECT_EQ(rangeLength(2, 1), 0);
    EXPECT_EQ(rangeLength(0, -1), 0);
    EXPECT_EQ(middleIndex(0, 4), 2);
    EXPECT_EQ(middleIndex(0, 1), 0);
    EXPECT_EQ(middleIndex(3, 4), 3);
    EXPECT_EQ(middleIndex(2, 2), 2);
    EXPECT_EQ(middleIndex(0, 3), 1);
    CHECK_REPORT();
}
