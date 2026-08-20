// Exercise 56-2  --  do two intervals touch, and what do they become
//
// An interval is a two-element vector: a[0] is its start, a[1] its end.
// Throughout this exercise you may ASSUME a starts no later than b, i.e.
// a[0] <= b[0]. (In the real problem that assumption is bought by sorting.)
//
// Under that assumption the test collapses to one comparison:
//
//       a[1] >= b[0]        a reaches at least as far as where b begins
//
//   [1,3] [2,6]   3 >= 2   overlap
//   [1,4] [4,5]   4 >= 4   overlap -- touching counts, the problem statement
//                          says [1,4] and [4,5] merge into [1,5]. Use >=, not >.
//   [1,3] [8,10]  3 >= 8   no
//
// And the merged interval is
//
//       {min(a[0], b[0]), max(a[1], b[1])}
//
// The max matters: [1,10] completely swallows [2,3], and taking b[1] as the new
// end would shrink the interval from 10 down to 3. This is the classic bug here.
//
// TIPS
//   return a[1] >= b[0];                            already a bool, no if needed
//   return {min(a[0], b[0]), max(a[1], b[1])};      brace-init builds the
//                                                   vector<int> to return
//   min and max are in <algorithm>; both arguments must have the same type.

#include "check.h"

// Task 1: do a and b overlap or touch? (assume a[0] <= b[0])
//   overlaps({1, 3}, {2, 6})  -> true
//   overlaps({1, 3}, {8, 10}) -> false
bool overlaps(const vector<int>& a, const vector<int>& b) {
    // TODO: one comparison
    // >>>
    return a[1] >= b[0];
    // <<<
    // STUB: return false;
}

// Task 2: the interval covering both. (assume they overlap)
//   mergeTwo({1, 3}, {2, 6})  -> {1, 6}
//   mergeTwo({1, 10}, {2, 3}) -> {1, 10}
vector<int> mergeTwo(const vector<int>& a, const vector<int>& b) {
    // TODO: leftmost start, rightmost end
    // >>>
    return {min(a[0], b[0]), max(a[1], b[1])};
    // <<<
    // STUB: return {};
}

int main() {
    EXPECT_TRUE(overlaps(vector<int>({1, 3}), vector<int>({2, 6})));
    EXPECT_TRUE(overlaps(vector<int>({1, 4}), vector<int>({4, 5})));
    EXPECT_TRUE(overlaps(vector<int>({1, 10}), vector<int>({2, 3})));
    EXPECT_FALSE(overlaps(vector<int>({1, 3}), vector<int>({8, 10})));
    EXPECT_FALSE(overlaps(vector<int>({1, 3}), vector<int>({4, 5})));

    EXPECT_EQ(mergeTwo(vector<int>({1, 3}), vector<int>({2, 6})), vector<int>({1, 6}));
    EXPECT_EQ(mergeTwo(vector<int>({1, 10}), vector<int>({2, 3})), vector<int>({1, 10}));
    EXPECT_EQ(mergeTwo(vector<int>({1, 4}), vector<int>({4, 5})), vector<int>({1, 5}));
    CHECK_REPORT();
}
