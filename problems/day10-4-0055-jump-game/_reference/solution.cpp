// 55. Jump Game
// https://leetcode.com/problems/jump-game/
//
// Fill in the method body, run `.\tools\run.ps1 55 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.

#include "check.h"

class Solution {
public:
    bool canJump(vector<int>& nums) {
        // TODO: exercise 2's scan, answered as a bool
        // >>>
        int reach = 0;
        for (int i = 0; i < (int)nums.size(); ++i) {
            if (i > reach) return false;
            reach = max(reach, i + nums[i]);
        }
        return true;
        // <<<
        // STUB: return false;
    }
};

int main() {
    Solution s;
    vector<int> a = {2, 3, 1, 1, 4};
    vector<int> b = {3, 2, 1, 0, 4};
    vector<int> c = {0};
    vector<int> d = {2, 0, 0};
    vector<int> e = {1, 0, 1, 0};
    EXPECT_TRUE(s.canJump(a));
    EXPECT_FALSE(s.canJump(b));
    EXPECT_TRUE(s.canJump(c));
    EXPECT_TRUE(s.canJump(d));
    EXPECT_FALSE(s.canJump(e));
    CHECK_REPORT();
}
