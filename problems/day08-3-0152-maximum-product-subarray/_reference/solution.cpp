// 152. Maximum Product Subarray
// https://leetcode.com/problems/maximum-product-subarray/
//
// Fill in the method body, run `.\tools\run.ps1 152 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.
//
// Exercise 1's sweep with exercise 2's pair as the state. Two cells never need to be
// looked up again once the next pair is computed, so keep them in two ints
// instead of two vectors -- the table would be pure overhead here.
//
// Three things to get right:
//   - curMax, curMin and best all start at nums[0], not at 0 or 1.
//   - compute both new values before assigning either of them.
//   - the answer is the best cell seen anywhere, not the last one.

#include "check.h"

class Solution {
public:
    int maxProduct(vector<int>& nums) {
        // TODO: sweep once, carrying (max, min) ending here, tracking the best
        // >>>
        int n = (int)nums.size();
        if (n == 0) return 0;
        int curMax = nums[0];
        int curMin = nums[0];
        int best = nums[0];
        for (int i = 1; i < n; ++i) {
            int x = nums[i];
            int hi = max(x, max(curMax * x, curMin * x));
            int lo = min(x, min(curMax * x, curMin * x));
            curMax = hi;
            curMin = lo;
            best = max(best, curMax);
        }
        return best;
        // <<<
        // STUB: return 0;
    }
};

int main() {
    Solution s;

    vector<int> a1 = {2, 3, -2, 4};
    EXPECT_EQ(s.maxProduct(a1), 6);

    vector<int> a2 = {-2, 3, -4};
    EXPECT_EQ(s.maxProduct(a2), 24);

    vector<int> a3 = {-2};
    EXPECT_EQ(s.maxProduct(a3), -2);

    vector<int> a4 = {2, -5, -2, -4, 3};
    EXPECT_EQ(s.maxProduct(a4), 24);

    vector<int> a5 = {-1, -2, -9, -6};
    EXPECT_EQ(s.maxProduct(a5), 108);

    vector<int> a6 = {0, 2};
    EXPECT_EQ(s.maxProduct(a6), 2);

    vector<int> a7 = {-2, 0, -1};
    EXPECT_EQ(s.maxProduct(a7), 0);

    vector<int> a8 = {3, -1, 4};
    EXPECT_EQ(s.maxProduct(a8), 4);
    CHECK_REPORT();
}
