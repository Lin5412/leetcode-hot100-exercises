// Exercise 189-3  --  the two pieces of arithmetic behind a right rotation
//
// Rotating right by k moves the element at index i to index (i + k) % n.
// Rotating by exactly n changes nothing, so only k % n ever matters. k is allowed
// to be far larger than n in this problem (k <= 10^5 with n as small as 1), and
// forgetting the % is the single most common way to blow up: `nums.begin() + k`
// with k > n walks straight off the end of the vector.
//
// TIPS
//   k % n           the remainder; n and k are both non-negative here, so there is
//                   no sign trap (C++ would give a negative remainder for negative k)
//   (i + k) % n     wraps a landing index back into 0 .. n-1
//
// Both tasks are one line each. The point is to have the two formulas straight
// before you use them.

#include "check.h"

// Task 1: how many positions does the array actually move?
//   effectiveShift(7, 3)  -> 3
//   effectiveShift(7, 10) -> 3      (10 = 7 + 3, and rotating by 7 is a no-op)
//   effectiveShift(7, 7)  -> 0
int effectiveShift(int n, int k) {
    // TODO: reduce k modulo n
    // >>>
    return k % n;
    // <<<
    // STUB: return -1;
}

// Task 2: after rotating right by k, which index does nums[i] end up at?
//   landingIndex(7, 3, 0) -> 3
//   landingIndex(7, 3, 4) -> 0      (4 + 3 = 7, which wraps to 0)
int landingIndex(int n, int k, int i) {
    // TODO: move i forward by k, wrapping around the end
    // >>>
    return (i + k) % n;
    // <<<
    // STUB: return -1;
}

int main() {
    EXPECT_EQ(effectiveShift(7, 3), 3);
    EXPECT_EQ(effectiveShift(7, 10), 3);
    EXPECT_EQ(effectiveShift(7, 7), 0);
    EXPECT_EQ(effectiveShift(7, 0), 0);
    EXPECT_EQ(effectiveShift(1, 5), 0);

    EXPECT_EQ(landingIndex(7, 3, 0), 3);
    EXPECT_EQ(landingIndex(7, 3, 4), 0);
    EXPECT_EQ(landingIndex(7, 3, 6), 2);
    EXPECT_EQ(landingIndex(4, 2, 3), 1);
    EXPECT_EQ(landingIndex(4, 0, 3), 3);
    CHECK_REPORT();
}
