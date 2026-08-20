// 240. Search a 2D Matrix II
// https://leetcode.com/problems/search-a-2d-matrix-ii/
//
// Fill in the method body, run `.\tools\run.ps1 240 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.

#include "check.h"

class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        // TODO: exercise 2's walk, answering true/false instead of counting
        // >>>
        int rows = (int)matrix.size();
        int r = 0;
        int c = (int)matrix[0].size() - 1;
        while (r < rows && c >= 0) {
            if (matrix[r][c] == target) return true;
            if (matrix[r][c] > target) {
                --c;
            } else {
                ++r;
            }
        }
        return false;
        // <<<
        // STUB: return false;
    }
};

int main() {
    Solution s;
    vector<vector<int>> m = {{1, 4, 7, 11, 15}, {2, 5, 8, 12, 19},
                             {3, 6, 9, 16, 22}, {10, 13, 14, 17, 24},
                             {18, 21, 23, 26, 30}};
    EXPECT_TRUE(s.searchMatrix(m, 5));
    EXPECT_TRUE(s.searchMatrix(m, 1));
    EXPECT_TRUE(s.searchMatrix(m, 30));
    EXPECT_TRUE(s.searchMatrix(m, 14));
    EXPECT_FALSE(s.searchMatrix(m, 20));
    EXPECT_FALSE(s.searchMatrix(m, 0));
    EXPECT_FALSE(s.searchMatrix(m, 31));

    vector<vector<int>> one = {{-5}};
    EXPECT_TRUE(s.searchMatrix(one, -5));
    EXPECT_FALSE(s.searchMatrix(one, 5));

    vector<vector<int>> row = {{1, 3, 5, 7}};
    EXPECT_TRUE(s.searchMatrix(row, 7));
    EXPECT_FALSE(s.searchMatrix(row, 6));

    vector<vector<int>> col = {{1}, {3}, {5}};
    EXPECT_TRUE(s.searchMatrix(col, 3));
    EXPECT_FALSE(s.searchMatrix(col, 4));
    CHECK_REPORT();
}
