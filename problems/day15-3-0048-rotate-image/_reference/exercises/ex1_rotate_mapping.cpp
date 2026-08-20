// Exercise 48-1  --  where does a cell land when the image turns 90 degrees?
//
// Rotating clockwise means every column of the input becomes a row of the
// output.  With
//
//     1 2 3            7 4 1
//     4 5 6    --->    8 5 2
//     7 8 9            9 6 3
//
// row 0 of the output (7 4 1) is column 0 of the input read BOTTOM TO TOP.
// Writing that down for a general cell:
//
//     out[r][c] == in[n - 1 - c][r]
//
// Check it on the picture before you believe it: out[0][0] is 7, and
// in[n-1-0][0] = in[2][0] is 7.  out[0][2] is 1, and in[0][0] is 1.
//
// TIPS
//   (int)matrix.size()      number of rows, cast because size() is unsigned
//   matrix[r][c]            the int at row r, column c
//   The whole task is one return statement. Getting the two indices in the
//   right order is the entire exercise -- this is the formula the real problem
//   is built on, so do not move on until the assertions below agree with you.

#include "check.h"

// Task: the value that ends up at (r, c) after matrix is rotated 90 degrees
// clockwise.  matrix itself is not modified.
//   matrix = {{1,2,3},{4,5,6},{7,8,9}},  rotatedValueAt(matrix, 0, 0) -> 7
int rotatedValueAt(const vector<vector<int>>& matrix, int r, int c) {
    // TODO: read the one cell of matrix that lands on (r, c)
    // >>>
    int n = (int)matrix.size();
    return matrix[n - 1 - c][r];
    // <<<
    // STUB: return -1;
}

int main() {
    vector<vector<int>> m3 = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    EXPECT_EQ(rotatedValueAt(m3, 0, 0), 7);
    EXPECT_EQ(rotatedValueAt(m3, 0, 1), 4);
    EXPECT_EQ(rotatedValueAt(m3, 0, 2), 1);
    EXPECT_EQ(rotatedValueAt(m3, 1, 1), 5);
    EXPECT_EQ(rotatedValueAt(m3, 2, 0), 9);
    EXPECT_EQ(rotatedValueAt(m3, 2, 2), 3);

    vector<vector<int>> m4 = {{5, 1, 9, 11}, {2, 4, 8, 10},
                              {13, 3, 6, 7}, {15, 14, 12, 16}};
    EXPECT_EQ(rotatedValueAt(m4, 0, 0), 15);
    EXPECT_EQ(rotatedValueAt(m4, 0, 3), 5);
    EXPECT_EQ(rotatedValueAt(m4, 3, 0), 16);
    EXPECT_EQ(rotatedValueAt(m4, 2, 1), 6);
    CHECK_REPORT();
}
