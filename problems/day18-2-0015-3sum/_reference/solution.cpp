// 15. 3Sum
// https://leetcode.com/problems/3sum/
//
// Fill in the method body, run `.\tools\run.ps1 15 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.

#include "check.h"

class Solution {
public:
    vector<vector<int>> threeSum(vector<int>& nums) {
        // TODO: sort, fix the smallest of the three, run exercise 2 on the part to
        // its right, and use exercise 3 twice so no triplet is reported twice
        // >>>
        sort(nums.begin(), nums.end());
        int n = (int)nums.size();
        vector<vector<int>> res;
        for (int i = 0; i + 2 < n; ++i) {
            if (nums[i] > 0) break;
            if (i > 0 && nums[i] == nums[i - 1]) continue;
            int l = i + 1, r = n - 1;
            while (l < r) {
                int total = nums[i] + nums[l] + nums[r];
                if (total < 0) {
                    ++l;
                } else if (total > 0) {
                    --r;
                } else {
                    res.push_back({nums[i], nums[l], nums[r]});
                    ++l;
                    --r;
                    while (l < r && nums[l] == nums[l - 1]) ++l;
                    while (l < r && nums[r] == nums[r + 1]) --r;
                }
            }
        }
        return res;
        // <<<
        // STUB: return {};
    }
};

int main() {
    Solution s;
    vector<int> a = {-1, 0, 1, 2, -1, -4};
    EXPECT_SET_EQ(s.threeSum(a), vector<vector<int>>({{-1, -1, 2}, {-1, 0, 1}}));
    vector<int> b = {0, 1, 1};
    EXPECT_SET_EQ(s.threeSum(b), vector<vector<int>>({}));
    vector<int> c = {0, 0, 0};
    EXPECT_SET_EQ(s.threeSum(c), vector<vector<int>>({{0, 0, 0}}));
    vector<int> d = {0, 0, 0, 0};
    EXPECT_SET_EQ(s.threeSum(d), vector<vector<int>>({{0, 0, 0}}));
    vector<int> e = {-2, 0, 1, 1, 2};
    EXPECT_SET_EQ(s.threeSum(e), vector<vector<int>>({{-2, 0, 2}, {-2, 1, 1}}));
    vector<int> f = {-4, -2, -2, -2, 0, 1, 2, 2, 2, 3, 3, 4, 4, 6, 6};
    EXPECT_SET_EQ(s.threeSum(f),
                  vector<vector<int>>({{-4, -2, 6}, {-4, 0, 4}, {-4, 1, 3},
                                       {-4, 2, 2}, {-2, -2, 4}, {-2, 0, 2}}));
    CHECK_REPORT();
}
