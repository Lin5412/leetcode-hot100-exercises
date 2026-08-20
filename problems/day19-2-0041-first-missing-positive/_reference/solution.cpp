// 41. First Missing Positive
// https://leetcode.com/problems/first-missing-positive/
//
// Fill in the method body, run `.\tools\run.ps1 41 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.
//
// Note that `nums` is taken by reference and this solution destroys it. That is
// allowed here, and it is the price of O(1) extra space.

#include "check.h"

class Solution {
public:
    int firstMissingPositive(vector<int>& nums) {
        // TODO: settle every index (ex1 + ex2), then read the answer off (ex3)
        // >>>
        int n = (int)nums.size();
        for (int i = 0; i < n; ++i) {
            while (nums[i] >= 1 && nums[i] <= n && nums[nums[i] - 1] != nums[i]) {
                int home = nums[i] - 1;
                swap(nums[i], nums[home]);
            }
        }
        for (int i = 0; i < n; ++i) {
            if (nums[i] != i + 1) return i + 1;
        }
        return n + 1;
        // <<<
        // STUB: return 0;
    }
};

int main() {
    Solution s;

    vector<int> a = {1, 2, 0};
    EXPECT_EQ(s.firstMissingPositive(a), 3);

    vector<int> b = {3, 4, -1, 1};
    EXPECT_EQ(s.firstMissingPositive(b), 2);

    vector<int> c = {7, 8, 9, 11, 12};
    EXPECT_EQ(s.firstMissingPositive(c), 1);

    vector<int> d = {1};
    EXPECT_EQ(s.firstMissingPositive(d), 2);

    vector<int> e = {2, 1};
    EXPECT_EQ(s.firstMissingPositive(e), 3);

    vector<int> f = {1, 1};
    EXPECT_EQ(s.firstMissingPositive(f), 2);

    vector<int> g = {2, 2, 2, 2};
    EXPECT_EQ(s.firstMissingPositive(g), 1);

    vector<int> h = {INT_MIN, INT_MAX};
    EXPECT_EQ(s.firstMissingPositive(h), 1);

    CHECK_REPORT();
}
