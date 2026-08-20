// 46. Permutations
// https://leetcode.com/problems/permutations/
//
// Fill in the method body, run `.\tools\run.ps1 46 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.

#include "check.h"

class Solution {
public:
    vector<vector<int>> permute(vector<int>& nums) {
        // TODO: exercise 2's walk, but store a snapshot of the path at depth == n
        return {};
    }
};

int main() {
    Solution s;
    vector<int> a = {1, 2, 3};
    EXPECT_SET_EQ(s.permute(a),
                  vector<vector<int>>({{1, 2, 3}, {1, 3, 2}, {2, 1, 3},
                                       {2, 3, 1}, {3, 1, 2}, {3, 2, 1}}));
    vector<int> b = {0, 1};
    EXPECT_SET_EQ(s.permute(b), vector<vector<int>>({{0, 1}, {1, 0}}));
    vector<int> c = {1};
    EXPECT_SET_EQ(s.permute(c), vector<vector<int>>({{1}}));
    vector<int> d = {1, 2, 3, 4};
    EXPECT_EQ(s.permute(d).size(), size_t(24));
    CHECK_REPORT();
}
