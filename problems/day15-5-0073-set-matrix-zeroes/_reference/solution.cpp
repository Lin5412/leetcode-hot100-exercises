// 73. Set Matrix Zeroes
// https://leetcode.com/problems/set-matrix-zeroes/
//
// Fill in the method body, run `.\tools\run.ps1 73 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.
//
// The method returns void: the answer is the state of `matrix` after the call,
// which is why every assertion below rebuilds its input first.
//
// Five phases, in this order. The order is the answer:
//   1. remember, in two plain bools, whether row 0 / column 0 originally held
//      a zero (exercise 1 gives you both scans)
//   2. mark the interior zeros on the border (exercise 3)
//   3. blank the interior cells whose row mark or column mark is set
//   4. only now blank row 0 if the bool from phase 1 says so (exercise 2)
//   5. same for column 0
// Doing phase 4 before phase 3 would erase every mark before it is read.

#include "check.h"

class Solution {
public:
    void setZeroes(vector<vector<int>>& matrix) {
        // TODO: the five phases above
        // >>>
        int rows = (int)matrix.size();
        int cols = (int)matrix[0].size();
        bool firstRowZero = false;
        bool firstColZero = false;
        for (int c = 0; c < cols; ++c) {
            if (matrix[0][c] == 0) firstRowZero = true;
        }
        for (int r = 0; r < rows; ++r) {
            if (matrix[r][0] == 0) firstColZero = true;
        }
        for (int r = 1; r < rows; ++r) {
            for (int c = 1; c < cols; ++c) {
                if (matrix[r][c] == 0) {
                    matrix[r][0] = 0;
                    matrix[0][c] = 0;
                }
            }
        }
        for (int r = 1; r < rows; ++r) {
            for (int c = 1; c < cols; ++c) {
                if (matrix[r][0] == 0 || matrix[0][c] == 0) matrix[r][c] = 0;
            }
        }
        if (firstRowZero) {
            for (int c = 0; c < cols; ++c) matrix[0][c] = 0;
        }
        if (firstColZero) {
            for (int r = 0; r < rows; ++r) matrix[r][0] = 0;
        }
        // <<<
        // STUB: return;
    }
};

int main() {
    Solution s;

    vector<vector<int>> a = {{1, 1, 1}, {1, 0, 1}, {1, 1, 1}};
    s.setZeroes(a);
    EXPECT_EQ(a, vector<vector<int>>({{1, 0, 1}, {0, 0, 0}, {1, 0, 1}}));

    vector<vector<int>> b = {{0, 1, 2, 0}, {3, 4, 5, 2}, {1, 3, 1, 5}};
    s.setZeroes(b);
    EXPECT_EQ(b, vector<vector<int>>({{0, 0, 0, 0}, {0, 4, 5, 0}, {0, 3, 1, 0}}));

    vector<vector<int>> c = {{1, 2, 3}, {4, 5, 6}};
    s.setZeroes(c);
    EXPECT_EQ(c, vector<vector<int>>({{1, 2, 3}, {4, 5, 6}}));

    vector<vector<int>> d = {{0}};
    s.setZeroes(d);
    EXPECT_EQ(d, vector<vector<int>>({{0}}));

    vector<vector<int>> e = {{1, 0}};
    s.setZeroes(e);
    EXPECT_EQ(e, vector<vector<int>>({{0, 0}}));

    vector<vector<int>> f = {{1}, {0}, {3}};
    s.setZeroes(f);
    EXPECT_EQ(f, vector<vector<int>>({{0}, {0}, {0}}));

    vector<vector<int>> g = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    s.setZeroes(g);
    EXPECT_EQ(g, vector<vector<int>>({{1, 2, 3}, {4, 5, 6}, {7, 8, 9}}));

    vector<vector<int>> h = {{0, 0}, {0, 0}};
    s.setZeroes(h);
    EXPECT_EQ(h, vector<vector<int>>({{0, 0}, {0, 0}}));
    CHECK_REPORT();
}
