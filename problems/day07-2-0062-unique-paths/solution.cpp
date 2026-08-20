// 62. Unique Paths
// https://leetcode.com/problems/unique-paths/
//
// Fill in the method body, run `.\tools\run.ps1 62 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.
//
// Exercise 1 builds the table and its edges, exercise 2 gives the rule for an interior
// cell, and the fill order is top to bottom, left to right. The answer is the
// bottom-right cell. Exercise 3's single rolling row is the same algorithm in O(n)
// space and is equally accepted; write the full table first.

#include "check.h"

class Solution {
public:
    int uniquePaths(int m, int n) {
        // TODO: build the table, fill the edges with 1, then the interior
        return -1;
    }
};

int main() {
    Solution s;

    EXPECT_EQ(s.uniquePaths(1, 1), 1);
    EXPECT_EQ(s.uniquePaths(3, 2), 3);
    EXPECT_EQ(s.uniquePaths(3, 7), 28);
    EXPECT_EQ(s.uniquePaths(7, 3), 28);
    EXPECT_EQ(s.uniquePaths(1, 100), 1);
    EXPECT_EQ(s.uniquePaths(3, 3), 6);
    EXPECT_EQ(s.uniquePaths(10, 10), 48620);
    EXPECT_EQ(s.uniquePaths(16, 16), 155117520);
    CHECK_REPORT();
}
