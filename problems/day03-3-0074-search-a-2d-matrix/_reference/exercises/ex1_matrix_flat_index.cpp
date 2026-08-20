// Exercise 74-1  --  treating an m x n matrix as one flat array
//
// The rows of this problem are sorted AND every row starts above where the
// previous row ended. So if you read the matrix row by row you get one single
// sorted sequence of m*n numbers. Reading position k of that sequence is:
//
//     row = k / cols        integer division
//     col = k % cols        remainder
//
// and the other direction is  k = row * cols + col.
// This exercise is only about that arithmetic; no searching yet.
//
// TIPS
//   vector<vector<int>> m = {{1, 3}, {5, 7}};   a 2 x 2 matrix
//   int rows = (int)m.size();                   number of rows
//   int cols = (int)m[0].size();                number of columns (row 0)
//   m[r][c]                                     the element at row r, column c
//   a / b and a % b are integer quotient and remainder for ints.
//
//   `.size()` returns size_t (unsigned). Mixing it into int arithmetic compiles
//   but warns, so cast it to int once, as shown above, and use ints afterwards.

#include "check.h"

// Task 1: which flat position does the element at (r, c) occupy?
//   m = {{1, 3, 5, 7}, {10, 11, 16, 20}}
//   flatIndex(m, 0, 0) -> 0      flatIndex(m, 1, 2) -> 6
int flatIndex(const vector<vector<int>>& m, int r, int c) {
    // TODO: one line of arithmetic, using the number of columns
    // >>>
    int cols = (int)m[0].size();
    return r * cols + c;
    // <<<
    // STUB: return -1;
}

// Task 2: which element sits at flat position k?
//   m = {{1, 3, 5, 7}, {10, 11, 16, 20}}
//   valueAt(m, 0) -> 1      valueAt(m, 4) -> 10      valueAt(m, 6) -> 16
int valueAt(const vector<vector<int>>& m, int k) {
    // TODO: split k into a row and a column, then index the matrix
    // >>>
    int cols = (int)m[0].size();
    return m[k / cols][k % cols];
    // <<<
    // STUB: return -1;
}

int main() {
    vector<vector<int>> m = {{1, 3, 5, 7}, {10, 11, 16, 20}, {23, 30, 34, 60}};
    vector<vector<int>> one = {{5}};
    vector<vector<int>> col = {{1}, {2}, {3}};

    EXPECT_EQ(flatIndex(m, 0, 0), 0);
    EXPECT_EQ(flatIndex(m, 0, 3), 3);
    EXPECT_EQ(flatIndex(m, 1, 2), 6);
    EXPECT_EQ(flatIndex(m, 2, 3), 11);
    EXPECT_EQ(flatIndex(one, 0, 0), 0);
    EXPECT_EQ(flatIndex(col, 2, 0), 2);

    EXPECT_EQ(valueAt(m, 0), 1);
    EXPECT_EQ(valueAt(m, 4), 10);
    EXPECT_EQ(valueAt(m, 6), 16);
    EXPECT_EQ(valueAt(m, 11), 60);
    EXPECT_EQ(valueAt(one, 0), 5);
    EXPECT_EQ(valueAt(col, 1), 2);
    CHECK_REPORT();
}
