// 279. Perfect Squares
// https://leetcode.com/problems/perfect-squares/
//
// Fill in the method body, run `.\tools\run.ps1 279 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.
//
// Exercise 3's table and order, exercise 2's minimum over choices in the cell, exercise
// 1's k * k as the enumeration. best[0] = 0 is the boundary; the answer is
// best[n].
//
// The squares can be enumerated inline with `for (int k = 1; k * k <= i; ++k)`
// instead of building the vector first -- both are fine, the inline version
// saves nothing but a line.

#include "check.h"

class Solution {
public:
    int numSquares(int n) {
        // TODO: table of n+1 cells, best[0] = 0, i ascending, min over squares
        // >>>
        vector<int> best(n + 1, INT_MAX);
        best[0] = 0;
        for (int i = 1; i <= n; ++i) {
            for (int k = 1; k * k <= i; ++k) {
                best[i] = min(best[i], best[i - k * k] + 1);
            }
        }
        return best[n];
        // <<<
        // STUB: return -1;
    }
};

int main() {
    Solution s;

    EXPECT_EQ(s.numSquares(12), 3);
    EXPECT_EQ(s.numSquares(13), 2);
    EXPECT_EQ(s.numSquares(1), 1);
    EXPECT_EQ(s.numSquares(2), 2);
    EXPECT_EQ(s.numSquares(3), 3);
    EXPECT_EQ(s.numSquares(4), 1);
    EXPECT_EQ(s.numSquares(43), 3);
    EXPECT_EQ(s.numSquares(10000), 1);

    // 9999 = 4^0 * (8 * 1249 + 7), the shape that provably needs four squares.
    // It is also the size check: n = 10^4 runs n * sqrt(n) = 10^6 steps.
    EXPECT_EQ(s.numSquares(9999), 4);
    CHECK_REPORT();
}
