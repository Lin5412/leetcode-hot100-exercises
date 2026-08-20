// Exercise 35-2  --  what lo and hi hold when the loop gives up
//
// Same loop as exercise 1, but this time target is guaranteed NOT to be in nums,
// so the loop always runs to exhaustion. Delete the `return mid` line, let the
// loop end, and report the final lo and hi.
//
//   lo = 0, hi = n - 1
//   while lo <= hi:
//       mid = lo + (hi - lo) / 2
//       if nums[mid] < target: lo = mid + 1
//       else:                  hi = mid - 1
//   return {lo, hi}
//
// Look hard at the numbers the assertions expect. Two facts fall out, and the
// first one is the whole answer to problem 35:
//   - lo ends up at the position where target WOULD have to be inserted to keep
//     the array sorted.
//   - hi always ends up at lo - 1. The range has crossed over and become empty.
//
// TIPS
//   pair<int, int> is a two-field struct: .first and .second.
//   return {lo, hi};              builds the pair from the two values
//   pair<int, int> p = {3, 4};    same thing spelled out
//   make_pair(3, 4)               the older spelling, used in the checks below
//   Note the semicolon after a brace-initialisation. `return {lo, hi};` and
//   `pair<int, int> p = {3, 4};` both need one, like any other statement.

#include "check.h"

// Task: run the loop to exhaustion and return the final {lo, hi}.
// target is never present in nums.
//   searchTrace({1, 3, 5, 6}, 2) -> {1, 0}
//   searchTrace({1, 3, 5, 6}, 7) -> {4, 3}
pair<int, int> searchTrace(const vector<int>& nums, int target) {
    // TODO: same loop, no early return, hand back where lo and hi stopped
    // >>>
    int lo = 0, hi = (int)nums.size() - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (nums[mid] < target) lo = mid + 1;
        else hi = mid - 1;
    }
    return {lo, hi};
    // <<<
    // STUB: return {0, 0};
}

int main() {
    vector<int> nums = {1, 3, 5, 6};
    EXPECT_EQ(searchTrace(nums, 0), make_pair(0, -1));
    EXPECT_EQ(searchTrace(nums, 2), make_pair(1, 0));
    EXPECT_EQ(searchTrace(nums, 4), make_pair(2, 1));
    EXPECT_EQ(searchTrace(nums, 7), make_pair(4, 3));
    EXPECT_EQ(searchTrace(vector<int>({}), 9), make_pair(0, -1));
    CHECK_REPORT();
}
