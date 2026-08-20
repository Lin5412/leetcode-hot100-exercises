// 35. Search Insert Position
// https://leetcode.com/problems/search-insert-position/
//
// Fill in the method body, run `.\tools\run.ps1 35 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.

#include "check.h"

class Solution {
public:
    int searchInsert(vector<int>& nums, int target) {
        // TODO: exercise 1's loop, ending the way exercise 2 showed you
        // >>>
        int lo = 0, hi = (int)nums.size() - 1;
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            if (nums[mid] == target) return mid;
            if (nums[mid] < target) lo = mid + 1;
            else hi = mid - 1;
        }
        return lo;
        // <<<
        // STUB: return 0;
    }
};

int main() {
    Solution s;
    vector<int> nums = {1, 3, 5, 6};
    EXPECT_EQ(s.searchInsert(nums, 5), 2);
    EXPECT_EQ(s.searchInsert(nums, 2), 1);
    EXPECT_EQ(s.searchInsert(nums, 7), 4);
    EXPECT_EQ(s.searchInsert(nums, 0), 0);
    EXPECT_EQ(s.searchInsert(nums, 1), 0);
    EXPECT_EQ(s.searchInsert(nums, 6), 3);
    vector<int> one = {1};
    EXPECT_EQ(s.searchInsert(one, 0), 0);
    EXPECT_EQ(s.searchInsert(one, 1), 0);
    EXPECT_EQ(s.searchInsert(one, 2), 1);
    CHECK_REPORT();
}
