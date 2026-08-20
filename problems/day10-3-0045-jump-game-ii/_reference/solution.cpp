// 45. Jump Game II
// https://leetcode.com/problems/jump-game-ii/
//
// Fill in the method body, run `.\tools\run.ps1 45 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.

#include "check.h"

class Solution {
public:
    int jump(vector<int>& nums) {
        // TODO: exercise 2's layers, but in one pass: sweep i from left to right,
        // keep the farthest reach seen so far, and close a layer when i arrives
        // at the current layer's right edge
        // >>>
        int n = (int)nums.size();
        int jumps = 0;
        int curEnd = 0;
        int farthest = 0;
        for (int i = 0; i + 1 < n; ++i) {
            farthest = max(farthest, i + nums[i]);
            if (i == curEnd) {
                ++jumps;
                curEnd = farthest;
            }
        }
        return jumps;
        // <<<
        // STUB: return -1;
    }
};

int main() {
    Solution s;
    vector<int> a = {2, 3, 1, 1, 4};
    EXPECT_EQ(s.jump(a), 2);
    vector<int> b = {2, 3, 0, 1, 4};
    EXPECT_EQ(s.jump(b), 2);
    vector<int> c = {1};
    EXPECT_EQ(s.jump(c), 0);
    vector<int> d = {1, 2};
    EXPECT_EQ(s.jump(d), 1);
    vector<int> e = {2, 1};
    EXPECT_EQ(s.jump(e), 1);
    vector<int> f = {1, 1, 1, 1};
    EXPECT_EQ(s.jump(f), 3);
    vector<int> g = {5, 1, 1};
    EXPECT_EQ(s.jump(g), 1);
    vector<int> h = {4, 1, 1, 3, 1, 1, 1};
    EXPECT_EQ(s.jump(h), 2);
    vector<int> i = {1, 2, 1, 1, 1};
    EXPECT_EQ(s.jump(i), 3);
    vector<int> j(10000, 1);
    EXPECT_EQ(s.jump(j), 9999);
    CHECK_REPORT();
}
