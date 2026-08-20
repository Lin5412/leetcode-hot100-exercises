// Exercise 76-4  --  the OTHER sliding window template: shortest, not longest
//
// Exercise 3-2's template answers "longest window that stays valid". This problem
// asks the opposite: "shortest window that becomes valid". The pointers still
// only move forward, but two things flip:
//
//   exercise 3-2                          this one
//   ------------------------------     ------------------------------
//   shrink WHILE the window is         shrink WHILE the window is
//   INVALID, to repair it              VALID, to squeeze it
//   record the answer AFTER the        record the answer INSIDE the
//   shrink loop, once valid            shrink loop, before each shrink
//   best starts at 0 and grows         best starts at "infinity" and shrinks
//
//   for right = 0 .. n-1:
//       let element right in
//       while the window is valid:
//           update the answer with the length right - left + 1
//           kick element left out
//           ++left
//
// Recording inside the loop is what makes it find the shortest: you keep
// squeezing from the left as long as validity survives, and the last length you
// recorded before validity broke is the tightest window ending at `right`.
//
// TIPS
//   INT_MAX                       the largest int, from <climits>; the usual
//                                 stand-in for "no answer yet" when you are
//                                 minimising
//   int best = INT_MAX;
//   best = min(best, right - left + 1);        std::min, from <algorithm>
//   return (best == INT_MAX) ? 0 : best;       translate "no answer" at the end
//   Do not name a local variable `min`, `max`, `count` or `size`.

#include "check.h"

// Task: the length of the SHORTEST contiguous stretch of `nums` whose sum is at
// least `target`; 0 if no stretch reaches it. All elements are > 0 and
// target > 0, so once a window reaches the target, dropping elements from the
// left is the only thing that can break it again.
//   shortestSumAtLeast({2,3,1,2,4,3}, 7) -> 2      (4+3)
//   shortestSumAtLeast({1,1,1,1}, 5)     -> 0
int shortestSumAtLeast(const vector<int>& nums, int target) {
    // TODO: expand with right, squeeze with left, record inside the squeeze
    // >>>
    int left = 0;
    int windowSum = 0;
    int best = INT_MAX;
    for (int right = 0; right < (int)nums.size(); ++right) {
        windowSum += nums[right];
        while (windowSum >= target) {
            best = min(best, right - left + 1);
            windowSum -= nums[left];
            ++left;
        }
    }
    return (best == INT_MAX) ? 0 : best;
    // <<<
    // STUB: return -1;
}

int main() {
    EXPECT_EQ(shortestSumAtLeast(vector<int>({2, 3, 1, 2, 4, 3}), 7), 2);
    EXPECT_EQ(shortestSumAtLeast(vector<int>({1, 1, 1, 1}), 5), 0);
    EXPECT_EQ(shortestSumAtLeast(vector<int>({1, 4, 4}), 4), 1);
    EXPECT_EQ(shortestSumAtLeast(vector<int>({1, 2, 3}), 6), 3);
    EXPECT_EQ(shortestSumAtLeast(vector<int>({5}), 5), 1);
    EXPECT_EQ(shortestSumAtLeast(vector<int>({5}), 6), 0);
    EXPECT_EQ(shortestSumAtLeast(vector<int>({}), 1), 0);
    EXPECT_EQ(shortestSumAtLeast(vector<int>({1, 1, 1, 1, 7}), 7), 1);
    EXPECT_EQ(shortestSumAtLeast(vector<int>({1, 2, 3, 4, 5}), 11), 3);
    CHECK_REPORT();
}
