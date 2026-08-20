// Exercise 53-2  --  take the maximum of a vector, correctly
//
// Trivial, except for one detail that costs people the submission: the starting
// value. Initialising the running maximum to 0 silently assumes the answer is
// non-negative. Here nums[i] can be as low as -10^4 and every element may be
// negative, in which case the true answer is negative and the 0 wins instead.
//
// Rule: seed the running maximum with the FIRST ELEMENT, never with 0.
//
// TIPS -- two ways, either is fine.
//
// (a) by hand:
//       int best = v[0];
//       for (int x : v) best = max(best, x);
//       return best;
//     `for (int x : v)` is the range-for: x takes each element of v in order.
//
// (b) with the standard algorithm:
//       return *max_element(v.begin(), v.end());
//     max_element is in <algorithm> and returns an ITERATOR to the largest
//     element, not the element. The leading * dereferences it. On an empty
//     range it returns v.end(), and dereferencing that crashes -- here the
//     input is guaranteed non-empty.

#include "check.h"

// Task: the largest element of a non-empty vector.
//   maxValue({-3, -1, -2}) -> -1
int maxValue(const vector<int>& v) {
    // TODO: seed with v[0], then sweep
    // >>>
    int best = v[0];
    for (int x : v) best = max(best, x);
    return best;
    // <<<
    // STUB: return 0;
}

int main() {
    EXPECT_EQ(maxValue(vector<int>({-3, -1, -2})), -1);
    EXPECT_EQ(maxValue(vector<int>({-2, 1, -2, 4, 3, 5, 6, 1, 5})), 6);
    EXPECT_EQ(maxValue(vector<int>({5, 9, 8, 15, 23})), 23);
    EXPECT_EQ(maxValue(vector<int>({-7})), -7);
    EXPECT_EQ(maxValue(vector<int>({1})), 1);
    CHECK_REPORT();
}
