// 34. Find First and Last Position of Element in Sorted Array
// https://leetcode.com/problems/find-first-and-last-position-of-element-in-sorted-array/
//
// Fill in the method body, run `.\tools\run.ps1 34 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode. The two
// private helpers go with it.

#include "check.h"

class Solution {
public:
    vector<int> searchRange(vector<int>& nums, int target) {
        // TODO: two bounds, then decide whether target is present at all
        // >>>
        int first = lowerBound(nums, target);
        if (first == (int)nums.size() || nums[first] != target) return {-1, -1};
        int last = upperBound(nums, target) - 1;
        return {first, last};
        // <<<
        // STUB: return {-1, -1};
    }

private:
    // Paste the two loops you wrote in the exercises.
    // >>>
    int lowerBound(const vector<int>& nums, int target) {
        int lo = 0, hi = (int)nums.size();
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (nums[mid] < target) lo = mid + 1;
            else hi = mid;
        }
        return lo;
    }

    int upperBound(const vector<int>& nums, int target) {
        int lo = 0, hi = (int)nums.size();
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (nums[mid] <= target) lo = mid + 1;
            else hi = mid;
        }
        return lo;
    }
    // <<<
};

int main() {
    Solution s;
    vector<int> nums = {5, 7, 7, 8, 8, 10};
    EXPECT_EQ(s.searchRange(nums, 8), vector<int>({3, 4}));
    EXPECT_EQ(s.searchRange(nums, 7), vector<int>({1, 2}));
    EXPECT_EQ(s.searchRange(nums, 5), vector<int>({0, 0}));
    EXPECT_EQ(s.searchRange(nums, 10), vector<int>({5, 5}));
    EXPECT_EQ(s.searchRange(nums, 6), vector<int>({-1, -1}));
    EXPECT_EQ(s.searchRange(nums, 4), vector<int>({-1, -1}));
    EXPECT_EQ(s.searchRange(nums, 11), vector<int>({-1, -1}));
    vector<int> empty;
    EXPECT_EQ(s.searchRange(empty, 0), vector<int>({-1, -1}));
    vector<int> same = {2, 2, 2, 2};
    EXPECT_EQ(s.searchRange(same, 2), vector<int>({0, 3}));
    CHECK_REPORT();
}
