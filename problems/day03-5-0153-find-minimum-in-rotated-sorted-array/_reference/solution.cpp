// 153. Find Minimum in Rotated Sorted Array
// https://leetcode.com/problems/find-minimum-in-rotated-sorted-array/
//
// Fill in the method body, run `.\tools\run.ps1 153 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.

#include "check.h"

class Solution {
public:
    int findMin(vector<int>& nums) {
        // TODO: exercise 2's shrinking loop, exercise 3's comparison as the test
        // >>>
        int lo = 0, hi = (int)nums.size() - 1;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (nums[mid] > nums[hi]) lo = mid + 1;
            else hi = mid;
        }
        return nums[lo];
        // <<<
        // STUB: return -1;
    }
};

int main() {
    Solution s;
    // findMin takes vector<int>&, so every argument must be a named variable.
    vector<int> a = {3, 4, 5, 1, 2};
    EXPECT_EQ(s.findMin(a), 1);
    vector<int> b = {4, 5, 6, 7, 0, 1, 2};
    EXPECT_EQ(s.findMin(b), 0);
    vector<int> c = {11, 13, 15, 17};
    EXPECT_EQ(s.findMin(c), 11);
    vector<int> d = {2, 1};
    EXPECT_EQ(s.findMin(d), 1);
    vector<int> e = {1, 2};
    EXPECT_EQ(s.findMin(e), 1);
    vector<int> f = {5};
    EXPECT_EQ(s.findMin(f), 5);
    vector<int> g = {5, 1, 2, 3, 4};
    EXPECT_EQ(s.findMin(g), 1);
    vector<int> h = {2, 3, 4, 5, 1};
    EXPECT_EQ(s.findMin(h), 1);
    vector<int> i = {-5000, 5000};
    EXPECT_EQ(s.findMin(i), -5000);
    CHECK_REPORT();
}
