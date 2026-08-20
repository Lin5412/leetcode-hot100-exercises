// 74. Search a 2D Matrix
// https://leetcode.com/problems/search-a-2d-matrix/
//
// Fill in the method body, run `.\tools\run.ps1 74 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.

#include "check.h"

class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        // TODO: exercise 2's loop, run over the flat positions of exercise 1
        // >>>
        int rows = (int)matrix.size();
        int cols = (int)matrix[0].size();
        int lo = 0, hi = rows * cols - 1;
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            int value = matrix[mid / cols][mid % cols];
            if (value == target) return true;
            if (value < target) lo = mid + 1;
            else hi = mid - 1;
        }
        return false;
        // <<<
        // STUB: return false;
    }
};

int main() {
    Solution s;
    // searchMatrix takes vector<vector<int>>&, a non-const reference, so the
    // argument has to be a named variable. A literal {{1,3},{5,7}} written
    // directly in the call is a temporary and will not bind.
    vector<vector<int>> m = {{1, 3, 5, 7}, {10, 11, 16, 20}, {23, 30, 34, 60}};
    EXPECT_TRUE(s.searchMatrix(m, 3));
    EXPECT_TRUE(s.searchMatrix(m, 1));
    EXPECT_TRUE(s.searchMatrix(m, 60));
    EXPECT_TRUE(s.searchMatrix(m, 10));
    EXPECT_TRUE(s.searchMatrix(m, 34));
    EXPECT_FALSE(s.searchMatrix(m, 13));
    EXPECT_FALSE(s.searchMatrix(m, 0));
    EXPECT_FALSE(s.searchMatrix(m, 61));
    EXPECT_FALSE(s.searchMatrix(m, 8));

    vector<vector<int>> one = {{1}};
    EXPECT_TRUE(s.searchMatrix(one, 1));
    EXPECT_FALSE(s.searchMatrix(one, 2));

    vector<vector<int>> col = {{1}, {3}, {5}};
    EXPECT_TRUE(s.searchMatrix(col, 5));
    EXPECT_FALSE(s.searchMatrix(col, 4));
    CHECK_REPORT();
}
