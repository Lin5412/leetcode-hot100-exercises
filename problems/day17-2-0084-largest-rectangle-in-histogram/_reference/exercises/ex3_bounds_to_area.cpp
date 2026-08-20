// Exercise 84-3  --  from the two boundaries to the width
//
// Fix a bar i and ask: what is the widest rectangle whose height is exactly
// heights[i]? It can be extended left and right as long as the bars are at
// least as tall as heights[i], so it stops one step before the nearest strictly
// shorter bar on each side. Call those two indices
//
//     left[i]   the nearest strictly shorter bar to the left, or -1 if none
//     right[i]  the nearest strictly shorter bar to the right, or n if none
//
// The rectangle then covers left[i]+1 .. right[i]-1, so
//
//     width = right[i] - left[i] - 1
//     area  = heights[i] * width
//
// The -1 and the n are sentinels chosen to make that one formula work at the
// ends without a special case; with left = -1 and right = n the width is the
// whole array. Every rectangle in the histogram is the best one for some bar
// (namely a shortest bar it contains), so taking the maximum over all i is the
// answer -- no rectangle is missed.
//
// TIPS
//   int n = (int)heights.size();
//   int width = right[i] - left[i] - 1;
//   int area = heights[i] * width;
//   Keep the running best in a variable named `best`, not `max`.
//   left and right are given to you here; producing them is exercise 2's job.

#include "check.h"

// Task: largest area, given the two boundary arrays.
//   heights = {2, 1, 5, 6, 2, 3}
//   left    = {-1, -1, 1, 2, 1, 4}
//   right   = {1, 6, 4, 4, 6, 6}
//   -> 10   (bar 2: height 5, width 4 - 1 - 1 = 2)
int maxAreaFromBounds(const vector<int>& heights, const vector<int>& left,
                      const vector<int>& right) {
    // TODO: one pass over the bars, one width formula
    // >>>
    int n = (int)heights.size();
    int best = 0;
    for (int i = 0; i < n; ++i) {
        int area = heights[i] * (right[i] - left[i] - 1);
        if (area > best) best = area;
    }
    return best;
    // <<<
    // STUB: return -1;
}

int main() {
    vector<int> h1({2, 1, 5, 6, 2, 3});
    vector<int> l1({-1, -1, 1, 2, 1, 4});
    vector<int> r1({1, 6, 4, 4, 6, 6});
    EXPECT_EQ(maxAreaFromBounds(h1, l1, r1), 10);

    vector<int> h2({2, 4});
    vector<int> l2({-1, 0});
    vector<int> r2({2, 2});
    EXPECT_EQ(maxAreaFromBounds(h2, l2, r2), 4);

    vector<int> h3({5});
    vector<int> l3({-1});
    vector<int> r3({1});
    EXPECT_EQ(maxAreaFromBounds(h3, l3, r3), 5);

    vector<int> h4({2, 2, 2});
    vector<int> l4({-1, -1, -1});
    vector<int> r4({3, 3, 3});
    EXPECT_EQ(maxAreaFromBounds(h4, l4, r4), 6);
    CHECK_REPORT();
}
