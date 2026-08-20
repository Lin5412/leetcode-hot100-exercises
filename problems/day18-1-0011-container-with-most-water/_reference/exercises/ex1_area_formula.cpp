// Exercise 11-1  --  the area of one container
//
// Two lines at indices l and r (l < r) hold water up to the SHORTER of the
// two, because water spills over the lower rim. The container is (r - l) wide,
// so it holds
//       min(height[l], height[r]) * (r - l)
// The heights of the lines strictly between l and r are irrelevant -- this is
// one container, not a landscape (that is problem 42).
//
// TIPS
//   min(a, b)   and   max(a, b)      from <algorithm>, already included
//   Both arguments must have the SAME type; min(0, v.size()) does not compile
//   because 0 is int and size() is size_t. Cast first: (int)v.size().
//   int best = 0;  then  best = max(best, cur);   is the running-maximum idiom.

#include "check.h"

// Task 1: the area of the container formed by the lines at l and r (l < r).
//   area({1, 8, 6, 2, 5, 4, 8, 3, 7}, 1, 8) -> 49    min(8, 7) * 7
//   area({1, 1}, 0, 1)                      -> 1
int area(const vector<int>& height, int l, int r) {
    // TODO: one line
    // >>>
    return min(height[l], height[r]) * (r - l);
    // <<<
    // STUB: return -1;
}

// Task 2: the best container whose LEFT line is fixed at index 0, i.e. the
// largest area over every choice of r. Returns 0 when there is no valid r.
//   bestFromFirstLine({1, 8, 6, 2, 5, 4, 8, 3, 7}) -> 8    min(1, x) * r, best at r = 8
//   bestFromFirstLine({4, 1, 1, 1})                -> 3
//   bestFromFirstLine({9})                         -> 0
int bestFromFirstLine(const vector<int>& height) {
    // TODO: scan r and keep the running maximum
    // >>>
    int best = 0;
    for (int r = 1; r < (int)height.size(); ++r) {
        best = max(best, area(height, 0, r));
    }
    return best;
    // <<<
    // STUB: return -1;
}

int main() {
    vector<int> h = {1, 8, 6, 2, 5, 4, 8, 3, 7};
    EXPECT_EQ(area(h, 1, 8), 49);
    EXPECT_EQ(area(h, 0, 1), 1);
    EXPECT_EQ(area(h, 1, 6), 40);
    EXPECT_EQ(area(vector<int>({1, 1}), 0, 1), 1);
    EXPECT_EQ(bestFromFirstLine(h), 8);
    EXPECT_EQ(bestFromFirstLine(vector<int>({4, 1, 1, 1})), 3);
    EXPECT_EQ(bestFromFirstLine(vector<int>({9})), 0);
    CHECK_REPORT();
}
