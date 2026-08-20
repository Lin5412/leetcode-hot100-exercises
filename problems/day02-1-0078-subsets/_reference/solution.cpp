// 78. Subsets
// https://leetcode.com/problems/subsets/
//
// Fill in the method body, run `.\tools\run.ps1 78 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.
//
// Either exercise works here. The reference uses the recursion of exercise 1; the
// bitmask loop of exercise 2 is just as acceptable and two lines shorter.

#include "check.h"

class Solution {
public:
    vector<vector<int>> subsets(vector<int>& nums) {
        // TODO: pick / skip per element, snapshot the path when all n decided
        // >>>
        int n = (int)nums.size();
        vector<vector<int>> res;
        vector<int> path;
        function<void(int)> dfs = [&](int i) {
            if (i == n) {
                res.push_back(path);
                return;
            }
            dfs(i + 1);
            path.push_back(nums[i]);
            dfs(i + 1);
            path.pop_back();
        };
        dfs(0);
        return res;
        // <<<
        // STUB: return {};
    }
};

int main() {
    Solution s;
    vector<int> a = {1, 2, 3};
    EXPECT_SET_EQ(s.subsets(a),
                  vector<vector<int>>({{}, {1}, {2}, {3}, {1, 2},
                                       {1, 3}, {2, 3}, {1, 2, 3}}));
    vector<int> b = {0};
    EXPECT_SET_EQ(s.subsets(b), vector<vector<int>>({{}, {0}}));
    vector<int> c = {1, 2, 3, 4, 5};
    EXPECT_EQ(s.subsets(c).size(), size_t(32));
    CHECK_REPORT();
}
