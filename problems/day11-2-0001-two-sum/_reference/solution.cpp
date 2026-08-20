// 1. Two Sum
// https://leetcode.com/problems/two-sum/
//
// Fill in the method body, run `.\tools\run.ps1 1 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.

#include "check.h"

class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        // TODO: exercise 3's ask-then-insert, where the question is "have I already
        // seen the number that would complete the pair?"
        // >>>
        unordered_map<int, int> seen;
        for (int i = 0; i < (int)nums.size(); ++i) {
            int need = target - nums[i];
            if (seen.count(need)) return {seen.at(need), i};
            seen[nums[i]] = i;
        }
        return {};
        // <<<
        // STUB: return {};
    }
};

int main() {
    Solution s;
    vector<int> a = {2, 7, 11, 15};
    vector<int> b = {3, 2, 4};
    vector<int> c = {3, 3};
    vector<int> d = {-1, -2, -3, -4, -5};
    EXPECT_EQ(s.twoSum(a, 9), vector<int>({0, 1}));
    EXPECT_EQ(s.twoSum(b, 6), vector<int>({1, 2}));
    EXPECT_EQ(s.twoSum(c, 6), vector<int>({0, 1}));
    EXPECT_EQ(s.twoSum(d, -8), vector<int>({2, 4}));
    CHECK_REPORT();
}
