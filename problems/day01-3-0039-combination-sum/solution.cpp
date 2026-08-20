// 39. Combination Sum
// https://leetcode.com/problems/combination-sum/
//
// Fill in the method body, run `.\tools\run.ps1 39 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.

#include "check.h"

class Solution {
public:
    vector<vector<int>> combinationSum(vector<int>& candidates, int target) {
        // TODO: exercise 2's start index + exercise 3's sort-and-break, and carry the
        // remaining target down the recursion instead of the current sum
        return {};
    }
};

int main() {
    Solution s;
    vector<int> a = {2, 3, 6, 7};
    EXPECT_SET_EQ(s.combinationSum(a, 7), vector<vector<int>>({{2, 2, 3}, {7}}));
    vector<int> b = {2, 3, 5};
    EXPECT_SET_EQ(s.combinationSum(b, 8),
                  vector<vector<int>>({{2, 2, 2, 2}, {2, 3, 3}, {3, 5}}));
    vector<int> c = {2};
    EXPECT_SET_EQ(s.combinationSum(c, 1), vector<vector<int>>({}));
    vector<int> d = {8, 7, 4, 3};
    EXPECT_SET_EQ(s.combinationSum(d, 11),
                  vector<vector<int>>({{3, 4, 4}, {3, 8}, {4, 7}}));
    CHECK_REPORT();
}
