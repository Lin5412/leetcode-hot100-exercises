// Exercise 42-1  --  the tallest bar in a range
//
// The water sitting on top of one column is decided by the tallest bar to its
// left and the tallest bar to its right, so the first thing to be able to
// write is "the tallest bar between two indices".
//
// TIPS
//   int best = 0;                    a running maximum, starting from 0
//   best = max(best, v[i]);          <algorithm>, both args must be int
//   for (int i = lo; i <= hi; ++i)   an INCLUSIVE range needs <=, not <
//   An empty range (lo > hi) must run zero iterations and return 0. Starting
//   `best` at 0 makes that fall out for free -- do not start it at v[lo],
//   which would read out of bounds.

#include "check.h"

// Task: the largest value of v in the inclusive index range [lo, hi].
// Heights are never negative, so an empty range answers 0, meaning "there is
// no wall on that side".
//   maxInRange({0, 1, 0, 2}, 0, 2) -> 1
//   maxInRange({0, 1, 0, 2}, 3, 3) -> 2
//   maxInRange({0, 1, 0, 2}, 2, 1) -> 0     (empty range)
int maxInRange(const vector<int>& v, int lo, int hi) {
    // TODO: one loop and a running maximum
    // >>>
    int best = 0;
    for (int i = lo; i <= hi; ++i) best = max(best, v[i]);
    return best;
    // <<<
    // STUB: return -1;
}

int main() {
    vector<int> v = {0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1};
    EXPECT_EQ(maxInRange(v, 0, 2), 1);
    EXPECT_EQ(maxInRange(v, 0, 11), 3);
    EXPECT_EQ(maxInRange(v, 4, 6), 1);
    EXPECT_EQ(maxInRange(v, 7, 7), 3);
    EXPECT_EQ(maxInRange(v, 5, 4), 0);
    EXPECT_EQ(maxInRange(v, 0, -1), 0);
    CHECK_REPORT();
}
