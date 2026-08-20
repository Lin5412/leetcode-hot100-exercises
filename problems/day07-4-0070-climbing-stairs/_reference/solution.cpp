// 70. Climbing Stairs
// https://leetcode.com/problems/climbing-stairs/
//
// Fill in the method body, run `.\tools\run.ps1 70 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.
//
// This is exercise 3 with the step sizes back to {1, 2}. Exercise 4's two variables
// solve it in O(1) space and are also accepted; write the array version first,
// it is the one that generalises to every other DP in this batch.
//
// Do NOT submit exercise 1's plain recursion: n = 45 needs about 2^45 calls and
// the assertion below will hang your terminal rather than fail.

#include "check.h"

class Solution {
public:
    int climbStairs(int n) {
        // TODO: fill ways[0..n] from the bottom up, return the last cell
        // >>>
        vector<int> ways(n + 1, 0);
        ways[0] = 1;
        for (int i = 1; i <= n; ++i) {
            ways[i] += ways[i - 1];
            if (i >= 2) ways[i] += ways[i - 2];
        }
        return ways[n];
        // <<<
        // STUB: return -1;
    }
};

int main() {
    Solution s;

    EXPECT_EQ(s.climbStairs(1), 1);
    EXPECT_EQ(s.climbStairs(2), 2);
    EXPECT_EQ(s.climbStairs(3), 3);
    EXPECT_EQ(s.climbStairs(4), 5);
    EXPECT_EQ(s.climbStairs(8), 34);
    EXPECT_EQ(s.climbStairs(20), 10946);
    EXPECT_EQ(s.climbStairs(45), 1836311903);
    CHECK_REPORT();
}
