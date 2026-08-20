// Exercise 70-3  --  the same table, filled bottom-up, and the fill order argument
//
// Turn exercise 2 upside down: instead of asking for ways(n) and letting the
// recursion dig downwards, fill an array from index 0 upwards. Every cell then
// reads cells that are already final, so no recursion and no memo check is
// needed at all.
//
//     ways[i] depends on ways[i-1] and ways[i-2]  ->  fill i increasing.
//
// That is the whole fill-order argument, and it is the same reasoning as #5's
// "fill by increasing length": write down which cells a cell reads, and the
// legal orders are whatever puts those cells first.
//
// To make sure you are reading the transition rather than copying the one you just wrote,
// this exercise changes the step sizes: you may now climb 1, 2 OR 3 stairs at a
// time. Same argument, three predecessors instead of two:
//
//     ways[i] = ways[i-1] + ways[i-2] + ways[i-3]
//
// and a predecessor that would fall off the left end simply does not exist, so
// it contributes nothing. Guard each term with its own if.
//
// TIPS
//   vector<int> ways(n + 1, 0);          n+1 slots, all zero
//   ways[0] = 1;                         the empty route, exactly as in exercise 1
//   if (i >= 2) ways[i] += ways[i - 2];  guard, then accumulate
//   ways[i] += ways[i - 1];              i >= 1 holds inside the loop already
//   return ways[n];
//   n = 0 must return 1, and the loop body simply never runs.

#include "check.h"

// Task: number of distinct ways to climb n stairs when a single step may cover
// 1, 2 or 3 stairs.
//   waysUpTo(3) -> 4     1+1+1, 1+2, 2+1, 3
//   waysUpTo(4) -> 7
int waysUpTo(int n) {
    // TODO: build the array from 0 upwards, three guarded terms per cell
    // >>>
    vector<int> ways(n + 1, 0);
    ways[0] = 1;
    for (int i = 1; i <= n; ++i) {
        ways[i] += ways[i - 1];
        if (i >= 2) ways[i] += ways[i - 2];
        if (i >= 3) ways[i] += ways[i - 3];
    }
    return ways[n];
    // <<<
    // STUB: return -1;
}

int main() {
    EXPECT_EQ(waysUpTo(1), 1);
    EXPECT_EQ(waysUpTo(2), 2);
    EXPECT_EQ(waysUpTo(3), 4);
    EXPECT_EQ(waysUpTo(4), 7);
    EXPECT_EQ(waysUpTo(5), 13);
    EXPECT_EQ(waysUpTo(6), 24);
    EXPECT_EQ(waysUpTo(10), 274);
    EXPECT_EQ(waysUpTo(0), 1);
    CHECK_REPORT();
}
