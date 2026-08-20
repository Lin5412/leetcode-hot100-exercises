// 33. Search in Rotated Sorted Array
// https://leetcode.com/problems/search-in-rotated-sorted-array/
//
// Fill in the method body, run `.\tools\run.ps1 33 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.

#include "check.h"

class Solution {
public:
    int search(vector<int>& nums, int target) {
        // TODO: problem 35's loop, but each step first asks which half is sorted
        // >>>
        int lo = 0, hi = (int)nums.size() - 1;
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            if (nums[mid] == target) return mid;
            if (nums[lo] <= nums[mid]) {
                if (nums[lo] <= target && target < nums[mid]) hi = mid - 1;
                else lo = mid + 1;
            } else {
                if (nums[mid] < target && target <= nums[hi]) lo = mid + 1;
                else hi = mid - 1;
            }
        }
        return -1;
        // <<<
        // STUB: return -1;
    }
};

int main() {
    Solution s;
    vector<int> nums = {4, 5, 6, 7, 0, 1, 2};
    EXPECT_EQ(s.search(nums, 0), 4);
    EXPECT_EQ(s.search(nums, 4), 0);
    EXPECT_EQ(s.search(nums, 7), 3);
    EXPECT_EQ(s.search(nums, 2), 6);
    EXPECT_EQ(s.search(nums, 3), -1);
    EXPECT_EQ(s.search(nums, 8), -1);
    vector<int> one = {1};
    EXPECT_EQ(s.search(one, 0), -1);
    EXPECT_EQ(s.search(one, 1), 0);
    vector<int> plain = {1, 3, 5};
    EXPECT_EQ(s.search(plain, 5), 2);
    EXPECT_EQ(s.search(plain, 1), 0);
    vector<int> two = {5, 1, 2, 3, 4};
    EXPECT_EQ(s.search(two, 1), 1);
    EXPECT_EQ(s.search(two, 5), 0);
    EXPECT_EQ(s.search(two, 4), 4);
    CHECK_REPORT();
}
