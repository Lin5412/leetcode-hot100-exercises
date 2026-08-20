// 54. Spiral Matrix
// https://leetcode.com/problems/spiral-matrix/
//
// Fill in the method body, run `.\tools\run.ps1 54 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.

#include "check.h"

class Solution {
public:
    vector<int> spiralOrder(vector<vector<int>>& matrix) {
        // TODO: read exercise 2's ring, then shrink the four boundaries and repeat
        // >>>
        vector<int> out;
        int top = 0;
        int bottom = (int)matrix.size() - 1;
        int left = 0;
        int right = (int)matrix[0].size() - 1;
        while (top <= bottom && left <= right) {
            for (int c = left; c <= right; ++c) out.push_back(matrix[top][c]);
            for (int r = top + 1; r <= bottom; ++r) out.push_back(matrix[r][right]);
            if (top < bottom && left < right) {
                for (int c = right - 1; c >= left; --c) out.push_back(matrix[bottom][c]);
                for (int r = bottom - 1; r > top; --r) out.push_back(matrix[r][left]);
            }
            ++top;
            --bottom;
            ++left;
            --right;
        }
        return out;
        // <<<
        // STUB: return {};
    }
};

int main() {
    Solution s;

    vector<vector<int>> a = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    EXPECT_EQ(s.spiralOrder(a), vector<int>({1, 2, 3, 6, 9, 8, 7, 4, 5}));

    vector<vector<int>> b = {{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}};
    EXPECT_EQ(s.spiralOrder(b), vector<int>({1, 2, 3, 4, 8, 12, 11, 10, 9, 5, 6, 7}));

    vector<vector<int>> c = {{7}};
    EXPECT_EQ(s.spiralOrder(c), vector<int>({7}));

    vector<vector<int>> d = {{1, 2, 3, 4, 5}};
    EXPECT_EQ(s.spiralOrder(d), vector<int>({1, 2, 3, 4, 5}));

    vector<vector<int>> e = {{1}, {2}, {3}, {4}, {5}};
    EXPECT_EQ(s.spiralOrder(e), vector<int>({1, 2, 3, 4, 5}));

    vector<vector<int>> f = {{1, 2}, {3, 4}};
    EXPECT_EQ(s.spiralOrder(f), vector<int>({1, 2, 4, 3}));

    vector<vector<int>> g = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}, {10, 11, 12}};
    EXPECT_EQ(s.spiralOrder(g),
              vector<int>({1, 2, 3, 6, 9, 12, 11, 10, 7, 4, 5, 8}));
    CHECK_REPORT();
}
