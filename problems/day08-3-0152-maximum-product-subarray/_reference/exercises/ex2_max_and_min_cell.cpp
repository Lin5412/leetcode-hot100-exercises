// Exercise 152-2  --  when one number per cell is not enough
//
// Replace the sum of exercise 1 by a product and the transition breaks. With sums,
// the best run ending at i-1 is the only history worth keeping. With products, a
// negative nums[i] turns the WORST history into the best one:
//
//     ... 2, 3 ...   ending-here max 6      then x = -2   ->  -12
//     ... -6 ...     ending-here min -6     then x = -2   ->   12
//
// So the state stores two numbers per position instead of one:
//
//     hi[i] = largest product of a subarray ending exactly at i
//     lo[i] = smallest product of a subarray ending exactly at i
//
// and both are chosen from the same three candidates: start fresh at x, extend
// the old maximum, extend the old minimum.
//
//     hi = max(x, max(prevMax * x, prevMin * x))
//     lo = min(x, min(prevMax * x, prevMin * x))
//
// A zero needs no special case: it makes all three candidates 0, so both cells
// become 0 and the run restarts by itself on the next element.
//
// The reason this exercise returns a pair is to force the one thing that actually
// goes wrong in the assembled solution: BOTH new values must be computed from
// the OLD pair. Overwriting prevMax before computing lo feeds a half-updated
// state into the next line, and the array where it shows up is not the one you
// will test with.
//
// TIPS
//   int hi = max(x, max(prevMax * x, prevMin * x));
//   int lo = min(x, min(prevMax * x, prevMin * x));
//   return make_pair(hi, lo);
//   max and min take exactly two arguments, so a three-way choice is written as
//   a nested call, as above.

#include "check.h"

// Task: given the pair (max, min) of products ending at the previous position
// and the value x sitting at this one, return the new (max, min) pair.
//   stepPair(6, 6, -2)  -> (-2, -12)
//   stepPair(-2, -12, 4) -> (4, -48)
pair<int, int> stepPair(int prevMax, int prevMin, int x) {
    // TODO: three candidates, largest into first, smallest into second
    // >>>
    int hi = max(x, max(prevMax * x, prevMin * x));
    int lo = min(x, min(prevMax * x, prevMin * x));
    return make_pair(hi, lo);
    // <<<
    // STUB: return make_pair(0, 0);
}

int main() {
    EXPECT_EQ(stepPair(2, 2, 3), make_pair(6, 3));
    EXPECT_EQ(stepPair(6, 6, -2), make_pair(-2, -12));
    EXPECT_EQ(stepPair(-2, -12, 4), make_pair(4, -48));
    EXPECT_EQ(stepPair(-2, -2, -1), make_pair(2, -1));
    EXPECT_EQ(stepPair(3, 3, 0), make_pair(0, 0));
    EXPECT_EQ(stepPair(0, 0, -1), make_pair(0, -1));
    EXPECT_EQ(stepPair(0, 0, 5), make_pair(5, 0));
    EXPECT_EQ(stepPair(1, -8, -3), make_pair(24, -3));
    CHECK_REPORT();
}
