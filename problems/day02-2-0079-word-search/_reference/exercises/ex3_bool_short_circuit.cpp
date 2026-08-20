// Exercise 79-3  --  a search that only has to find ONE answer
//
// The searches in #17 and #46 collected every answer, so they ran to the very end. This
// one answers a yes/no question, so the moment any branch succeeds the whole
// search is over. That changes the shape of the recursion: it returns bool, and
// every recursive call is wrapped in the same three words.
//
//       if (dfs(...)) return true;      // a branch succeeded, propagate it up
//       ...
//       return false;                   // every branch was tried, none worked
//
// The `if (...) return true;` is what makes the search stop early. Writing
// `dfs(...);` on its own line instead throws the answer away and the function
// always returns false -- a mistake that produces no warning at all.
//
// The task below has nothing to do with grids on purpose: the pattern is the
// point, not the board.
//
//   dfs(idx, sum):
//       if idx == nums.size(): return sum == target
//       if dfs(idx + 1, sum + nums[idx]): return true      // take nums[idx]
//       return dfs(idx + 1, sum)                            // skip it
//
// TIPS
//   function<bool(size_t, int)> dfs = [&](size_t idx, int sum) {
//       ...
//   };
//   return dfs(0, 0);
//   idx is size_t so that `idx == nums.size()` compares two values of the same
//   type. If you make idx an int, cast: `idx == (int)nums.size()`.
//   nums.size() returns size_t. Comparing it against an int with == compiles
//   but warns under -Wall, and a warning is a failed run here.

#include "check.h"

// Task: can some subset of nums (each element used at most once) add up
// exactly to target? The empty subset sums to 0.
//   canReachSum({3, 34, 4, 12, 5, 2}, 9)  -> true    4 + 5
//   canReachSum({3, 34, 4, 12, 5, 2}, 30) -> false
bool canReachSum(const vector<int>& nums, int target) {
    // TODO: take it or skip it, and stop as soon as one branch works
    // >>>
    function<bool(size_t, int)> dfs = [&](size_t idx, int sum) {
        if (idx == nums.size()) return sum == target;
        if (dfs(idx + 1, sum + nums[idx])) return true;
        return dfs(idx + 1, sum);
    };
    return dfs(0, 0);
    // <<<
    // STUB: return false;
}

int main() {
    vector<int> nums = {3, 34, 4, 12, 5, 2};
    EXPECT_TRUE(canReachSum(nums, 9));
    EXPECT_TRUE(canReachSum(nums, 26));
    EXPECT_FALSE(canReachSum(nums, 30));
    EXPECT_TRUE(canReachSum(nums, 0));
    EXPECT_TRUE(canReachSum(nums, 60));
    EXPECT_FALSE(canReachSum(nums, 61));
    EXPECT_TRUE(canReachSum(vector<int>({5}), 5));
    EXPECT_FALSE(canReachSum(vector<int>({5}), 3));
    EXPECT_TRUE(canReachSum(vector<int>({}), 0));
    EXPECT_FALSE(canReachSum(vector<int>({}), 1));
    CHECK_REPORT();
}
