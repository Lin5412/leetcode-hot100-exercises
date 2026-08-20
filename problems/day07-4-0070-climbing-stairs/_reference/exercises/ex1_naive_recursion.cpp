// Exercise 70-1  --  the transition, written as plain recursion
//
// Problem #5 asked three questions about a DP: what is the STATE, where
// does one cell COME FROM, in what ORDER may the cells be filled. This problem
// is the smallest possible example of all three, so the DP batch starts here.
//
// Before any table, write the counting argument. To stand on step n you must
// have taken your last step from n-1 (a 1-step) or from n-2 (a 2-step), and
// those two groups of routes share nothing and cover everything. So
//
//     ways(n) = ways(n - 1) + ways(n - 2)
//
// The recursion has to stop somewhere, and the two stopping values are what a
// DP calls the BASE CASES:
//
//     ways(0) = 1     one way to stand still: take no step at all
//     ways(1) = 1     one way: a single 1-step
//
// ways(0) = 1 and not 0 is the point to get right. The empty route is a route.
// If you set it to 0 the whole table collapses to zero.
//
// This exercise writes exactly that as a recursive function, with no table at all.
// It is correct and it is unusably slow (it recomputes the same n over and over,
// O(2^n) calls), which is precisely the gap exercise 2 closes.
//
// TIPS
//   No STL, no container. A base case guard, then one line adding two calls.
//   The tests stop at n = 20, because n = 45 would take longer than your day.

#include "check.h"

// Task: how many distinct ways are there to climb n stairs taking 1 or 2 steps
// at a time? Count by recursion only.
//   countWays(2) -> 2      1+1, 2
//   countWays(3) -> 3      1+1+1, 1+2, 2+1
int countWays(int n) {
    // TODO: base cases first, then the two recursive calls
    // >>>
    if (n <= 1) return 1;
    return countWays(n - 1) + countWays(n - 2);
    // <<<
    // STUB: return -1;
}

int main() {
    EXPECT_EQ(countWays(1), 1);
    EXPECT_EQ(countWays(2), 2);
    EXPECT_EQ(countWays(3), 3);
    EXPECT_EQ(countWays(4), 5);
    EXPECT_EQ(countWays(5), 8);
    EXPECT_EQ(countWays(10), 89);
    EXPECT_EQ(countWays(20), 10946);
    EXPECT_EQ(countWays(0), 1);
    CHECK_REPORT();
}
