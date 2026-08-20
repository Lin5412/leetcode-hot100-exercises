// Exercise 48-2  --  transpose a square matrix in place
//
// Transposing means mirroring across the main diagonal: the cell (r, c) swaps
// with the cell (c, r).
//
//     1 2 3            1 4 7
//     4 5 6    --->    2 5 8
//     7 8 9            3 6 9
//
// The only real trap: if the inner loop starts at c = 0 you swap every pair
// TWICE and the matrix comes back unchanged. Touch each pair once by keeping
// the inner loop strictly above the diagonal, c = r + 1 .. n - 1. Cells on the
// diagonal (r == c) swap with themselves and need nothing.
//
// TIPS
//   int n = (int)matrix.size();       square, so this is rows and columns both
//   swap(a, b);                       exchanges two values, from <algorithm>
//   swap(matrix[r][c], matrix[c][r]); exactly what one step of the mirror is
//   for (int r = 0; r < n; ++r)
//       for (int c = r + 1; c < n; ++c) { ... }
//
// This function returns void and edits the caller's matrix, which works because
// the parameter is a REFERENCE (vector<vector<int>>&). Drop the & and you would
// be shuffling a private copy and the assertions would all fail.

#include "check.h"

// Task: mirror matrix across its main diagonal, in place.
//   {{1,2},{3,4}}  becomes  {{1,3},{2,4}}
void transpose(vector<vector<int>>& matrix) {
    // TODO: swap each above-diagonal cell with its mirror
    // >>>
    int n = (int)matrix.size();
    for (int r = 0; r < n; ++r) {
        for (int c = r + 1; c < n; ++c) {
            swap(matrix[r][c], matrix[c][r]);
        }
    }
    // <<<
    // STUB: return;
}

int main() {
    vector<vector<int>> a = {{1, 2}, {3, 4}};
    transpose(a);
    EXPECT_EQ(a, vector<vector<int>>({{1, 3}, {2, 4}}));

    vector<vector<int>> b = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    transpose(b);
    EXPECT_EQ(b, vector<vector<int>>({{1, 4, 7}, {2, 5, 8}, {3, 6, 9}}));

    vector<vector<int>> c = {{7}};
    transpose(c);
    EXPECT_EQ(c, vector<vector<int>>({{7}}));

    // Transposing twice must give the original back.
    vector<vector<int>> d = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    transpose(d);
    transpose(d);
    EXPECT_EQ(d, vector<vector<int>>({{1, 2, 3}, {4, 5, 6}, {7, 8, 9}}));
    CHECK_REPORT();
}
