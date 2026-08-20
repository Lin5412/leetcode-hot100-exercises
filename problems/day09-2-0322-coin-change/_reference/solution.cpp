// 322. Coin Change
// https://leetcode.com/problems/coin-change/
//
// Fill in the method body, run `.\tools\run.ps1 322 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.
//
// Structurally identical to problem 279: a table indexed by the amount, cell 0
// seeded with 0, i ascending, and each cell a minimum over every possible last
// step. Two differences, both from exercise 2: the steps are the given coins rather
// than the squares, and unreachable amounts exist, so cells carry the sentinel
// amount + 1 and the final cell is translated to -1.
//
// amount can be 0, and then the answer is 0 -- the table is a single cell and
// the loop never runs.

#include "check.h"

class Solution {
public:
    int coinChange(vector<int>& coins, int amount) {
        // TODO: sentinel-filled table, best[0] = 0, min over coins, then -1 test
        // >>>
        int sentinel = amount + 1;
        vector<int> best(amount + 1, sentinel);
        best[0] = 0;
        for (int i = 1; i <= amount; ++i) {
            for (int c : coins) {
                if (c > i) continue;
                if (best[i - c] == sentinel) continue;
                if (best[i - c] + 1 < best[i]) best[i] = best[i - c] + 1;
            }
        }
        if (best[amount] > amount) return -1;
        return best[amount];
        // <<<
        // STUB: return 0;
    }
};

int main() {
    Solution s;

    vector<int> c1 = {1, 2, 5};
    EXPECT_EQ(s.coinChange(c1, 11), 3);

    vector<int> c2 = {2};
    EXPECT_EQ(s.coinChange(c2, 3), -1);

    vector<int> c3 = {1, 3, 4};
    EXPECT_EQ(s.coinChange(c3, 6), 2);

    vector<int> c4 = {2, 5, 10, 1};
    EXPECT_EQ(s.coinChange(c4, 27), 4);

    // A coin larger than the amount must be skipped, not used as an index.
    vector<int> c5 = {2147483647};
    EXPECT_EQ(s.coinChange(c5, 2), -1);

    vector<int> c6 = {186, 419, 83, 408};
    EXPECT_EQ(s.coinChange(c6, 6249), 20);

    vector<int> c7 = {1};
    EXPECT_EQ(s.coinChange(c7, 0), 0);
    CHECK_REPORT();
}
