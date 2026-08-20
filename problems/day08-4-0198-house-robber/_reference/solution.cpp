// 198. House Robber
// https://leetcode.com/problems/house-robber/
//
// Fill in the method body, run `.\tools\run.ps1 198 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.
//
// This is exercise 1's table plumbing, exercise 3's two boundary cells, and exercise 2's
// transition in the loop body. Answer = the last cell, because the state is
// "best over the first i+1 houses".
//
// Writing it with exercise 4's two rolling ints is equally accepted; do the table
// version first, then rewrite it that way if you want the O(1) space.

#include "check.h"

class Solution {
public:
    int rob(vector<int>& nums) {
        // TODO: table, two base cells, then max(skip, rob) left to right
        // >>>
        int n = (int)nums.size();
        if (n == 0) return 0;
        if (n == 1) return nums[0];
        vector<int> best(n, 0);
        best[0] = nums[0];
        best[1] = max(nums[0], nums[1]);
        for (int i = 2; i < n; ++i) {
            best[i] = max(best[i - 1], best[i - 2] + nums[i]);
        }
        return best[n - 1];
        // <<<
        // STUB: return -1;
    }
};

int main() {
    Solution s;

    vector<int> a1 = {1, 2, 3, 1};
    EXPECT_EQ(s.rob(a1), 4);

    vector<int> a2 = {2, 7, 9, 3, 1};
    EXPECT_EQ(s.rob(a2), 12);

    vector<int> a3 = {5};
    EXPECT_EQ(s.rob(a3), 5);

    vector<int> a4 = {2, 1, 1, 2};
    EXPECT_EQ(s.rob(a4), 4);

    vector<int> a5 = {100, 1, 1, 100};
    EXPECT_EQ(s.rob(a5), 200);

    vector<int> a6 = {2, 3};
    EXPECT_EQ(s.rob(a6), 3);

    vector<int> a7 = {0};
    EXPECT_EQ(s.rob(a7), 0);
    CHECK_REPORT();
}
