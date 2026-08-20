// 118. Pascal's Triangle
// https://leetcode.com/problems/pascals-triangle/
//
// Fill in the method body, run `.\tools\run.ps1 118 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.
//
// Exercise 1 builds the container, exercise 2 (or exercise 3) turns one row into the
// next. Here they meet: keep the rows in the result and read the previous row
// straight out of it, or keep a local `row` variable and bump it each round.
// Either is fine, both are O(numRows^2).

#include "check.h"

class Solution {
public:
    vector<vector<int>> generate(int numRows) {
        // TODO: one row per round, each interior entry a sum of two above
        // >>>
        vector<vector<int>> res;
        for (int i = 0; i < numRows; ++i) {
            vector<int> row(i + 1, 1);
            for (int j = 1; j < i; ++j) {
                row[j] = res[i - 1][j - 1] + res[i - 1][j];
            }
            res.push_back(row);
        }
        return res;
        // <<<
        // STUB: return {};
    }
};

int main() {
    Solution s;

    EXPECT_EQ(s.generate(1), vector<vector<int>>({{1}}));
    EXPECT_EQ(s.generate(2), vector<vector<int>>({{1}, {1, 1}}));
    EXPECT_EQ(s.generate(3), vector<vector<int>>({{1}, {1, 1}, {1, 2, 1}}));
    EXPECT_EQ(s.generate(5), vector<vector<int>>({{1},
                                                  {1, 1},
                                                  {1, 2, 1},
                                                  {1, 3, 3, 1},
                                                  {1, 4, 6, 4, 1}}));
    EXPECT_EQ((int)s.generate(30).size(), 30);
    CHECK_REPORT();
}
