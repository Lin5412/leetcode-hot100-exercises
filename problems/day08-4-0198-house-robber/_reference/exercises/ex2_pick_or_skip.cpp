// Exercise 198-2  --  the transition: one cell, two ways to arrive
//
// State for the real problem:
//
//     best[i] means "the most money obtainable from houses 0..i,
//                    never taking two adjacent houses"
//
// Read that sentence twice. best[i] is NOT "the money if house i is robbed",
// and it is NOT "the money of the best single house". It is the answer to the
// whole problem restricted to the first i+1 houses. That is why best[n-1] is
// the answer to the problem itself.
//
// Now the transition. Standing at house i there are exactly two possibilities,
// and each one leads back to a cell that is already known:
//
//   skip house i   ->  nothing changes, the total is best[i-1]
//   rob house i    ->  house i-1 is then forbidden, so the total is
//                      best[i-2] + nums[i]
//
// The cell takes whichever is larger. That is the entire algorithm; the rest of
// the problem is table plumbing.
//
// This exercise isolates that single decision. You are handed the two earlier cells
// as plain ints, so there is no table and no loop to get wrong.
//
// TIPS
//   return max(oneBack, twoBack + money);
//   max needs both arguments to have the same type; all three parameters here
//   are int, so nothing to cast.
//   Do not clamp anything to 0: nums[i] is never negative in this problem, and
//   inventing extra max(0, ...) calls is how a correct transition gets broken.

#include "check.h"

// Task: the value of one cell.
//   twoBack  is best[i-2], the best total up to two houses earlier
//   oneBack  is best[i-1], the best total up to the previous house
//   money    is nums[i], the money in the house you are standing on
//
//   bestHere(2, 7, 9) -> 11    rob it: 2 + 9 beats skipping for 7
//   bestHere(0, 7, 3) -> 7     skip it: 0 + 3 loses to 7
int bestHere(int twoBack, int oneBack, int money) {
    // TODO: the larger of "skip" and "rob"
    // >>>
    return max(oneBack, twoBack + money);
    // <<<
    // STUB: return -1;
}

int main() {
    EXPECT_EQ(bestHere(2, 7, 9), 11);
    EXPECT_EQ(bestHere(0, 7, 3), 7);
    EXPECT_EQ(bestHere(1, 2, 3), 4);
    EXPECT_EQ(bestHere(11, 11, 1), 12);
    EXPECT_EQ(bestHere(0, 0, 5), 5);
    EXPECT_EQ(bestHere(5, 5, 0), 5);
    EXPECT_EQ(bestHere(400, 400, 400), 800);
    CHECK_REPORT();
}
