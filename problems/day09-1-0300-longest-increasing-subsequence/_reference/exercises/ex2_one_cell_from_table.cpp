// Exercise 300-2  --  the transition when the previous cell is not enough
//
// Same state as exercise 1, but for subsequences:
//
//     len[i] = length of the longest strictly increasing SUBSEQUENCE
//              that ends exactly at index i
//
// Because elements may be skipped, the subsequence before nums[i] can end at ANY
// earlier index j, not just at i-1. The only requirement is nums[j] < nums[i],
// so that appending nums[i] keeps it increasing:
//
//     len[i] = 1 + max over all j < i with nums[j] < nums[i] of len[j]
//
// and when no such j exists, nums[i] starts a subsequence of its own, so the
// cell is 1. Writing the default as 1 up front and then letting the loop improve
// it is the tidy way to say that.
//
// This is where the O(n^2) comes from: every cell scans every earlier cell. It
// is also why the table cannot collapse into two variables the way exercise 1's
// did -- cell i may read cell 0.
//
// Strict `<` matters: with `<=` the array [7, 7, 7] would report 3.
//
// TIPS
//   int res = 1;
//   for (int j = 0; j < i; ++j) { ... }
//   if (nums[j] < nums[i] && len[j] + 1 > res) res = len[j] + 1;
//   return res;
//   `len` holds exactly the cells 0..i-1 here, so len[j] is always in range.
//   Equivalent one-liner inside the if: res = max(res, len[j] + 1);

#include "check.h"

// Task: the value of cell i, given every earlier cell.
//   nums = {10, 9, 2, 5, 3, 7, 101, 18}
//   lisCell(nums, 3, {1, 1, 1}) -> 2          5 extends the 2 at index 2
//   lisCell(nums, 0, {})        -> 1          nothing before it
int lisCell(const vector<int>& nums, int i, const vector<int>& len) {
    // TODO: default 1, then take the best earlier cell whose value is smaller
    // >>>
    int res = 1;
    for (int j = 0; j < i; ++j) {
        if (nums[j] < nums[i] && len[j] + 1 > res) res = len[j] + 1;
    }
    return res;
    // <<<
    // STUB: return -1;
}

int main() {
    vector<int> nums = {10, 9, 2, 5, 3, 7, 101, 18};
    EXPECT_EQ(lisCell(nums, 3, vector<int>({1, 1, 1})), 2);
    EXPECT_EQ(lisCell(nums, 0, vector<int>({})), 1);
    EXPECT_EQ(lisCell(nums, 1, vector<int>({1})), 1);
    EXPECT_EQ(lisCell(nums, 5, vector<int>({1, 1, 1, 2, 2})), 3);
    EXPECT_EQ(lisCell(nums, 6, vector<int>({1, 1, 1, 2, 2, 3})), 4);
    EXPECT_EQ(lisCell(nums, 7, vector<int>({1, 1, 1, 2, 2, 3, 4})), 4);

    // Equal values must not chain: strictly increasing only.
    vector<int> flat = {7, 7, 7};
    EXPECT_EQ(lisCell(flat, 2, vector<int>({1, 1})), 1);

    // The best predecessor is not necessarily the nearest one.
    vector<int> zig = {1, 2, 3, 0, 4};
    EXPECT_EQ(lisCell(zig, 4, vector<int>({1, 2, 3, 1})), 4);
    CHECK_REPORT();
}
