// Exercise 53-1  --  the DP state: best sum of a subarray ENDING AT each index
//
// Same move as the DP days: instead of asking about the whole array at once,
// ask a question that can only be answered one way per index.
//
//   best[i] = the largest sum among all subarrays that END exactly at index i
//
// A subarray ending at i either extends the best one ending at i-1, or starts
// fresh at i. There is no third option, so
//
//   best[0] = nums[0]
//   best[i] = max(best[i - 1] + nums[i], nums[i])
//
// which is the whole algorithm (it is called Kadane's). Notice what "start
// fresh" means concretely: if best[i-1] is negative, dragging it along can only
// hurt, so it gets dropped.
//
//   nums = -2  1 -3  4 -1  2  1 -5  4
//   best = -2  1 -2  4  3  5  6  1  5
//
// TIPS
//   if (nums.empty()) return {};       guard first, best[0] needs an element
//   vector<int> best(nums.size());     size() ints, all value-initialised to 0
//   best[0] = nums[0];
//   for (size_t i = 1; i < nums.size(); ++i) { ... }
//   max(a, b)          from <algorithm>; BOTH arguments must have the exact
//                      same type, or it fails to deduce which max to call
//   Do not name a local variable max / min / count / size / find. With
//   `using namespace std;` those names already refer to standard functions, and
//   the resulting error message does not mention your variable at all.

#include "check.h"

// Task: return the vector of best-sum-ending-here values.
//   bestEndingHere({1})          -> {1}
//   bestEndingHere({5, 4, -1})   -> {5, 9, 8}
vector<int> bestEndingHere(const vector<int>& nums) {
    // TODO: fill best[i] with the recurrence above
    // >>>
    if (nums.empty()) return {};
    vector<int> best(nums.size());
    best[0] = nums[0];
    for (size_t i = 1; i < nums.size(); ++i) {
        best[i] = max(best[i - 1] + nums[i], nums[i]);
    }
    return best;
    // <<<
    // STUB: return {};
}

int main() {
    EXPECT_EQ(bestEndingHere(vector<int>({-2, 1, -3, 4, -1, 2, 1, -5, 4})),
              vector<int>({-2, 1, -2, 4, 3, 5, 6, 1, 5}));
    EXPECT_EQ(bestEndingHere(vector<int>({5, 4, -1, 7, 8})),
              vector<int>({5, 9, 8, 15, 23}));
    EXPECT_EQ(bestEndingHere(vector<int>({-3, -1, -2})), vector<int>({-3, -1, -2}));
    EXPECT_EQ(bestEndingHere(vector<int>({1})), vector<int>({1}));
    EXPECT_EQ(bestEndingHere(vector<int>({})), vector<int>({}));
    CHECK_REPORT();
}
