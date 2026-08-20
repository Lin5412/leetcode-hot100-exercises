// Exercise 73-2  --  write zeros along a whole row / a whole column
//
// The mirror image of exercise 1: same two loop shapes, but assigning instead of
// reading. Both functions return void and edit the caller's matrix through the
// reference parameter `vector<vector<int>>&`.
//
// TIPS
//   int rows = (int)matrix.size();
//   int cols = (int)matrix[0].size();
//   matrix[r][c] = 0;
//
// Note how the assertions below are written: the matrix is rebuilt before each
// call, because a function that edits its argument leaves the previous one
// wrecked. Any test you add yourself has to do the same.

#include "check.h"

// Task 1: set every cell of row r to 0.
//   {{1,2},{3,4}} with r = 0  becomes  {{0,0},{3,4}}
void blankRow(vector<vector<int>>& matrix, int r) {
    // TODO: fix the row, sweep the columns
    // >>>
    int cols = (int)matrix[0].size();
    for (int c = 0; c < cols; ++c) {
        matrix[r][c] = 0;
    }
    // <<<
    // STUB: return;
}

// Task 2: set every cell of column c to 0.
//   {{1,2},{3,4}} with c = 1  becomes  {{1,0},{3,0}}
void blankCol(vector<vector<int>>& matrix, int c) {
    // TODO: fix the column, sweep the rows
    // >>>
    int rows = (int)matrix.size();
    for (int r = 0; r < rows; ++r) {
        matrix[r][c] = 0;
    }
    // <<<
    // STUB: return;
}

int main() {
    vector<vector<int>> a = {{1, 2}, {3, 4}};
    blankRow(a, 0);
    EXPECT_EQ(a, vector<vector<int>>({{0, 0}, {3, 4}}));

    vector<vector<int>> b = {{1, 2}, {3, 4}};
    blankCol(b, 1);
    EXPECT_EQ(b, vector<vector<int>>({{1, 0}, {3, 0}}));

    vector<vector<int>> c = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    blankRow(c, 2);
    EXPECT_EQ(c, vector<vector<int>>({{1, 2, 3}, {4, 5, 6}, {0, 0, 0}}));

    vector<vector<int>> d = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    blankCol(d, 0);
    EXPECT_EQ(d, vector<vector<int>>({{0, 2, 3}, {0, 5, 6}, {0, 8, 9}}));

    vector<vector<int>> e = {{1, 2, 3}, {4, 5, 6}};
    blankRow(e, 0);
    blankCol(e, 2);
    EXPECT_EQ(e, vector<vector<int>>({{0, 0, 0}, {4, 5, 0}}));
    CHECK_REPORT();
}
