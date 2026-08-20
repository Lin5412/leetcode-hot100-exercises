// Exercise 42-2  --  how much water stands on ONE column
//
// Stop thinking about ponds and start thinking about a single column of width
// 1. Water above column i is held in place by the tallest bar somewhere to its
// left and the tallest bar somewhere to its right. It rises to the lower of
// those two rims and then spills, and the column's own bar takes up the bottom
// part of that space:
//
//       water[i] = min(leftMax, rightMax) - height[i]
//
// where leftMax and rightMax INCLUDE column i itself. With that convention the
// result can never be negative (both maxima are at least height[i]), but the
// max(0, ...) below is written anyway: it costs nothing and it is what makes
// the formula safe if you ever define the maxima as strictly-outside.
//
// The total is just the sum over every column. That is the whole problem: no
// pond is ever identified as an object, no left/right boundary is ever
// searched for.
//
// TIPS
//   max(0, min(leftMax, rightMax) - h)      nested calls, both from <algorithm>
//   int total = 0;  total += ...;           accumulate in a loop
//   Do not name it `sum`, `count` or `size`; those names collide with names
//   from std and produce error messages that point nowhere near the problem.

#include "check.h"

// Task 1: the water above a single column.
//   waterAt(0, 1, 2) -> 1
//   waterAt(2, 2, 3) -> 0
int waterAt(int height, int leftMax, int rightMax) {
    // TODO: one line
    // >>>
    return max(0, min(leftMax, rightMax) - height);
    // <<<
    // STUB: return -1;
}

// Task 2: the total, given the two maxima of every column precomputed. All
// three vectors have the same length.
//   totalWater({2, 0, 2}, {2, 2, 2}, {2, 2, 2}) -> 2
int totalWater(const vector<int>& height, const vector<int>& leftMax,
               const vector<int>& rightMax) {
    // TODO: add up task 1 over every index
    // >>>
    int total = 0;
    for (int i = 0; i < (int)height.size(); ++i) {
        total += waterAt(height[i], leftMax[i], rightMax[i]);
    }
    return total;
    // <<<
    // STUB: return -1;
}

int main() {
    EXPECT_EQ(waterAt(0, 1, 2), 1);
    EXPECT_EQ(waterAt(0, 3, 3), 3);
    EXPECT_EQ(waterAt(2, 2, 3), 0);
    EXPECT_EQ(waterAt(5, 5, 5), 0);
    EXPECT_EQ(waterAt(1, 4, 0), 0);
    EXPECT_EQ(totalWater(vector<int>({2, 0, 2}), vector<int>({2, 2, 2}),
                         vector<int>({2, 2, 2})), 2);
    EXPECT_EQ(totalWater(vector<int>({3, 1, 2}), vector<int>({3, 3, 3}),
                         vector<int>({3, 2, 2})), 1);
    EXPECT_EQ(totalWater(vector<int>({}), vector<int>({}), vector<int>({})), 0);
    CHECK_REPORT();
}
