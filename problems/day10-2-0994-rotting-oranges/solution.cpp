// 994. Rotting Oranges
// https://leetcode.com/problems/rotting-oranges/
//
// Fill in the method body, run `.\tools\run.ps1 994 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.

#include "check.h"

class Solution {
public:
    int orangesRotting(vector<vector<int>>& grid) {
        // TODO: seed the queue with every rotten orange (exercise 1), BFS with a
        // distance grid (exercise 2), then read the answer off it (exercise 3)
        return -2;
    }
};

int main() {
    Solution s;
    vector<vector<int>> g1 = {{2, 1, 1}, {1, 1, 0}, {0, 1, 1}};
    EXPECT_EQ(s.orangesRotting(g1), 4);

    vector<vector<int>> g2 = {{2, 1, 1}, {0, 1, 1}, {1, 0, 1}};
    EXPECT_EQ(s.orangesRotting(g2), -1);

    vector<vector<int>> g3 = {{0, 2}};
    EXPECT_EQ(s.orangesRotting(g3), 0);

    vector<vector<int>> g4 = {{0}};
    EXPECT_EQ(s.orangesRotting(g4), 0);

    vector<vector<int>> g5 = {{1}};
    EXPECT_EQ(s.orangesRotting(g5), -1);

    vector<vector<int>> g6 = {{2, 2}, {1, 1}};
    EXPECT_EQ(s.orangesRotting(g6), 1);

    // Two rot sources meeting in the middle: the far cell is 2 minutes away, not
    // 4. This is what multi-source BFS buys you.
    vector<vector<int>> g7 = {{2, 1, 1, 1, 2}};
    EXPECT_EQ(s.orangesRotting(g7), 2);

    vector<vector<int>> g8 = {{2, 1, 1, 1, 1}};
    EXPECT_EQ(s.orangesRotting(g8), 4);
    CHECK_REPORT();
}
