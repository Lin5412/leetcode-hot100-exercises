// 53. Maximum Subarray
// https://leetcode.com/problems/maximum-subarray/
//
// Fill in the method body, run `.\tools\run.ps1 53 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.
//
// ex1 + ex2 already solve this: build the best-ending-here vector, take its
// maximum. Try to do it in one pass instead -- best[i] only ever reads
// best[i-1], so a single int can replace the whole vector.

#include "check.h"

class Solution {
public:
    int maxSubArray(vector<int>& nums) {
        // TODO: Kadane, keeping the running best and the global best
        // >>>
        int cur = nums[0];
        int best = nums[0];
        for (size_t i = 1; i < nums.size(); ++i) {
            cur = max(cur + nums[i], nums[i]);
            best = max(best, cur);
        }
        return best;
        // <<<
        // STUB: return 0;
    }
};

int main() {
    Solution s;

    vector<int> a = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
    EXPECT_EQ(s.maxSubArray(a), 6);

    vector<int> b = {5, 4, -1, 7, 8};
    EXPECT_EQ(s.maxSubArray(b), 23);

    vector<int> c = {-3, -1, -2};
    EXPECT_EQ(s.maxSubArray(c), -1);

    vector<int> d = {1};
    EXPECT_EQ(s.maxSubArray(d), 1);

    vector<int> e = {-1};
    EXPECT_EQ(s.maxSubArray(e), -1);

    vector<int> f = {-2, -1, -3};
    EXPECT_EQ(s.maxSubArray(f), -1);

    vector<int> g = {8, -19, 5, -4, 20};
    EXPECT_EQ(s.maxSubArray(g), 21);

    CHECK_REPORT();
}
