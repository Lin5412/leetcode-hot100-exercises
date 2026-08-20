// Exercise 3-2  --  the sliding window template
//
// New technique, and the only new idea of #3 and #76. Read this
// header slowly; the exercise below is deliberately NOT about strings, so that
// what you take away is the shape and not one problem's details.
//
// The setting: you want the best contiguous stretch of an array or string that
// satisfies some condition. Checking every stretch is O(n^2). The window trick
// makes it O(n), and it rests on one property of the condition:
//
//     if a window is invalid, growing it further can never make it valid again.
//
// When that holds, you can keep a window [left, right] and move both pointers
// forward only, never backward:
//
//     for right = 0 .. n-1:
//         let element right INTO the window            (expand)
//         while the window is invalid:                 (repair)
//             kick element left OUT of the window
//             ++left
//         the window is valid now -- update the answer with its length
//
// Each of left and right moves at most n times in total, so the whole loop is
// O(n) even though it contains a nested while.
//
// Three details that decide whether it works:
//   - the window is [left, right], both inclusive, so its length is
//     right - left + 1. Off by one here and every answer is off by one.
//   - the "let in" and "kick out" steps must be exact opposites, so whatever
//     summary you keep of the window stays truthful.
//   - the answer is updated AFTER the repair loop, when the window is valid.
//
// TIPS
//   int left = 0, best = 0;              declare and initialise, mind the types
//   for (int right = 0; right < (int)nums.size(); ++right) { ... }
//   windowSum += nums[right];            let one element in
//   windowSum -= nums[left];             kick one element out
//   best = max(best, right - left + 1);  std::max of two ints, from <algorithm>
//
// Do not name a local variable `count`, `max`, `min`, `size`, `data` or `find`:
// `using namespace std;` puts std functions with those names in scope and the
// resulting error message will not look like the mistake you made.

#include "check.h"

// Task: the length of the longest contiguous stretch of `nums` whose sum is at
// most `limit`. Every element is >= 0 and limit >= 0, so the property above
// holds: once the sum is over the limit, adding more can only make it worse.
// An empty stretch is allowed, so the answer is never negative.
//   longestSumAtMost({1,2,3,4,5}, 6) -> 3      (1+2+3 == 6)
//   longestSumAtMost({5}, 4)         -> 0      (no stretch fits)
int longestSumAtMost(const vector<int>& nums, int limit) {
    // TODO: expand with right, repair with left, update after the repair
    // >>>
    int left = 0;
    int best = 0;
    int windowSum = 0;
    for (int right = 0; right < (int)nums.size(); ++right) {
        windowSum += nums[right];
        while (windowSum > limit) {
            windowSum -= nums[left];
            ++left;
        }
        best = max(best, right - left + 1);
    }
    return best;
    // <<<
    // STUB: return -1;
}

int main() {
    EXPECT_EQ(longestSumAtMost(vector<int>({1, 2, 3, 4, 5}), 6), 3);
    EXPECT_EQ(longestSumAtMost(vector<int>({2, 1, 1, 1, 3}), 3), 3);
    EXPECT_EQ(longestSumAtMost(vector<int>({1, 1, 1, 1}), 0), 0);
    EXPECT_EQ(longestSumAtMost(vector<int>({1, 1, 1, 1}), 4), 4);
    EXPECT_EQ(longestSumAtMost(vector<int>({5}), 5), 1);
    EXPECT_EQ(longestSumAtMost(vector<int>({5}), 4), 0);
    EXPECT_EQ(longestSumAtMost(vector<int>({}), 10), 0);
    EXPECT_EQ(longestSumAtMost(vector<int>({0, 0, 0}), 0), 3);
    EXPECT_EQ(longestSumAtMost(vector<int>({9, 1, 1, 1, 9}), 3), 3);
    CHECK_REPORT();
}
