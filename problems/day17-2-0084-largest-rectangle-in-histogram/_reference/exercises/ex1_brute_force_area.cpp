// Exercise 84-1  --  the O(n^2) answer, so you know what the fast one must produce
//
// Any rectangle in the histogram is decided by the range of bars it spans: pick
// a left end i and a right end j, and the tallest rectangle covering exactly
// i..j has height min(heights[i..j]) and width j - i + 1. So the answer is the
// best value of that over all pairs, and you never have to guess a height.
//
// Written directly that is two nested loops, and the inner one can carry the
// running minimum instead of recomputing it, which makes it O(n^2) rather than
// O(n^3). With n up to 1e5 that is 1e10 operations -- far too slow to submit,
// which is exactly why the real solution needs the monotonic stack. Write it
// anyway: it is the oracle you check the fast version against.
//
// TIPS
//   int n = (int)heights.size();
//   for (int i = 0; i < n; ++i) { for (int j = i; j < n; ++j) { ... } }
//   int low = heights[i];            running minimum of the range i..j
//   if (heights[j] < low) low = heights[j];
//   int area = low * (j - i + 1);
//   Do not name a local variable min / max / count / size: with
//   `using namespace std;` those collide with std functions and the error
//   message will not mention your variable at all.

#include "check.h"

// Task: the largest rectangle area, by trying every range.
//   bruteForceArea({2, 1, 5, 6, 2, 3}) -> 10   (bars 5 and 6, height 5, width 2)
//   bruteForceArea({2, 4})             -> 4
int bruteForceArea(const vector<int>& heights) {
    // TODO: every (i, j) range, carrying the running minimum height
    // >>>
    int n = (int)heights.size();
    int best = 0;
    for (int i = 0; i < n; ++i) {
        int low = heights[i];
        for (int j = i; j < n; ++j) {
            if (heights[j] < low) low = heights[j];
            int area = low * (j - i + 1);
            if (area > best) best = area;
        }
    }
    return best;
    // <<<
    // STUB: return -1;
}

int main() {
    EXPECT_EQ(bruteForceArea(vector<int>({2, 1, 5, 6, 2, 3})), 10);
    EXPECT_EQ(bruteForceArea(vector<int>({2, 4})), 4);
    EXPECT_EQ(bruteForceArea(vector<int>({5})), 5);
    EXPECT_EQ(bruteForceArea(vector<int>({2, 2, 2})), 6);
    EXPECT_EQ(bruteForceArea(vector<int>({0, 9})), 9);
    EXPECT_EQ(bruteForceArea(vector<int>({4, 2, 0, 3, 2, 5})), 6);
    CHECK_REPORT();
}
