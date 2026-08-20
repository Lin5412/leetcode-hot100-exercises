// Exercise 45-1  --  how far can one group of positions take you
//
// Today's greedy needs exactly one primitive: given a set of positions you can
// already stand on, what is the farthest index any of them can reach in one
// more jump? From index i you may land anywhere in [i, i + nums[i]], so the
// farthest single position i reaches is i + nums[i], and for a whole range it is
// the maximum of that over the range.
//
// Note the shape of the value: i + nums[i] is an INDEX, not a distance. Mixing
// the two up is the main way people get this problem wrong. It may point past
// the end of the array, and that is fine, it just means the end is reachable.
//
// TIPS
//   int best = 0;
//   for (int i = lo; i <= hi; ++i) best = max(best, i + nums[i]);
//       max lives in <algorithm>; both arguments must be int.
//   return best;
//   Do not name it `max` or `count`. `best`, `farthest`, `reach` are all fine.
//   lo and hi are both valid indices and lo <= hi always holds here.

#include "check.h"

// Task: the farthest index reachable in one jump from any index in [lo, hi].
//   nums = {2, 3, 1, 1, 4}, lo = 0, hi = 0  ->  2        0 + 2
//   nums = {2, 3, 1, 1, 4}, lo = 1, hi = 2  ->  4        1 + 3 beats 2 + 1
int farthestFrom(const vector<int>& nums, int lo, int hi) {
    // TODO: scan the window, keep the largest i + nums[i]
    // >>>
    int best = 0;
    for (int i = lo; i <= hi; ++i) {
        best = max(best, i + nums[i]);
    }
    return best;
    // <<<
    // STUB: return -1;
}

int main() {
    vector<int> a = {2, 3, 1, 1, 4};
    EXPECT_EQ(farthestFrom(a, 0, 0), 2);
    EXPECT_EQ(farthestFrom(a, 1, 2), 4);
    EXPECT_EQ(farthestFrom(a, 0, 4), 8);
    EXPECT_EQ(farthestFrom(a, 2, 3), 4);

    vector<int> b = {1, 1, 1};
    EXPECT_EQ(farthestFrom(b, 0, 0), 1);
    EXPECT_EQ(farthestFrom(b, 1, 1), 2);
    EXPECT_EQ(farthestFrom(b, 0, 2), 3);

    // A zero means "this position jumps nowhere", but it is still a position:
    // index 2 reaches index 2.
    vector<int> c = {2, 3, 0, 1, 4};
    EXPECT_EQ(farthestFrom(c, 2, 2), 2);
    EXPECT_EQ(farthestFrom(c, 1, 2), 4);

    vector<int> d = {0};
    EXPECT_EQ(farthestFrom(d, 0, 0), 0);
    CHECK_REPORT();
}
