// Exercise 73-1  --  does this row / this column contain a zero?
//
// Two loops that look almost the same but move different indices. Writing both
// once, deliberately, is what stops you from mixing them up later.
//
// TIPS
//   int rows = (int)matrix.size();        how many rows
//   int cols = (int)matrix[0].size();     how many columns (row 0 is a vector<int>)
//   matrix[r][c]                          the int at row r, column c
//   Scanning a row: r is fixed, c runs 0 .. cols - 1.
//   Scanning a column: c is fixed, r runs 0 .. rows - 1.
//   Return true the moment you see a zero; return false after the loop ends.
//
// The (int) casts matter: size() has type size_t, which is unsigned, and
// comparing it against an int is a warning. Cast once into an int variable and
// use that variable everywhere afterwards.

#include "check.h"

// Task 1: does row r contain at least one zero?
//   matrix = {{1,1,1},{1,0,1},{1,1,1}}
//   rowHasZero(matrix, 0) -> false        rowHasZero(matrix, 1) -> true
bool rowHasZero(const vector<vector<int>>& matrix, int r) {
    // TODO: fix the row, sweep the columns
    // >>>
    int cols = (int)matrix[0].size();
    for (int c = 0; c < cols; ++c) {
        if (matrix[r][c] == 0) return true;
    }
    return false;
    // <<<
    // STUB: return true;
}

// Task 2: does column c contain at least one zero?
//   colHasZero(matrix, 0) -> false        colHasZero(matrix, 1) -> true
bool colHasZero(const vector<vector<int>>& matrix, int c) {
    // TODO: fix the column, sweep the rows
    // >>>
    int rows = (int)matrix.size();
    for (int r = 0; r < rows; ++r) {
        if (matrix[r][c] == 0) return true;
    }
    return false;
    // <<<
    // STUB: return true;
}

int main() {
    vector<vector<int>> m = {{1, 1, 1}, {1, 0, 1}, {1, 1, 1}};
    EXPECT_FALSE(rowHasZero(m, 0));
    EXPECT_TRUE(rowHasZero(m, 1));
    EXPECT_FALSE(rowHasZero(m, 2));
    EXPECT_FALSE(colHasZero(m, 0));
    EXPECT_TRUE(colHasZero(m, 1));
    EXPECT_FALSE(colHasZero(m, 2));

    vector<vector<int>> n = {{0, 1, 2, 0}, {3, 4, 5, 2}, {1, 3, 1, 5}};
    EXPECT_TRUE(rowHasZero(n, 0));
    EXPECT_FALSE(rowHasZero(n, 1));
    EXPECT_TRUE(colHasZero(n, 0));
    EXPECT_FALSE(colHasZero(n, 1));
    EXPECT_TRUE(colHasZero(n, 3));
    CHECK_REPORT();
}
