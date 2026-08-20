// 48. Rotate Image
// https://leetcode.com/problems/rotate-image/
//
// Fill in the method body, run `.\tools\run.ps1 48 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.
//
// The method returns void: the answer is the state of `matrix` after the call,
// which is why every assertion below rebuilds its input first.

#include "check.h"

class Solution {
public:
    void rotate(vector<vector<int>>& matrix) {
        // TODO: exercise 2 then exercise 3, in that order
        // >>>
        int n = (int)matrix.size();
        for (int r = 0; r < n; ++r) {
            for (int c = r + 1; c < n; ++c) {
                swap(matrix[r][c], matrix[c][r]);
            }
        }
        for (vector<int>& row : matrix) {
            reverse(row.begin(), row.end());
        }
        // <<<
        // STUB: return;
    }
};

int main() {
    Solution s;

    vector<vector<int>> a = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    s.rotate(a);
    EXPECT_EQ(a, vector<vector<int>>({{7, 4, 1}, {8, 5, 2}, {9, 6, 3}}));

    vector<vector<int>> b = {{5, 1, 9, 11}, {2, 4, 8, 10},
                             {13, 3, 6, 7}, {15, 14, 12, 16}};
    s.rotate(b);
    EXPECT_EQ(b, vector<vector<int>>({{15, 13, 2, 5}, {14, 3, 4, 1},
                                      {12, 6, 8, 9}, {16, 7, 10, 11}}));

    vector<vector<int>> c = {{1}};
    s.rotate(c);
    EXPECT_EQ(c, vector<vector<int>>({{1}}));

    vector<vector<int>> d = {{1, 2}, {3, 4}};
    s.rotate(d);
    EXPECT_EQ(d, vector<vector<int>>({{3, 1}, {4, 2}}));

    // Four rotations bring the image back to where it started.
    vector<vector<int>> e = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    for (int i = 0; i < 4; ++i) s.rotate(e);
    EXPECT_EQ(e, vector<vector<int>>({{1, 2, 3}, {4, 5, 6}, {7, 8, 9}}));
    CHECK_REPORT();
}
