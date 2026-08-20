// Exercise 51-1  --  build the board that the answer must look like
//
// The problem wants each solution as a vector<string>: n rows, each row a
// string of n characters, '.' everywhere except one 'Q'.
//
// TIPS
//   string(n, '.')                 a string of n copies of '.'
//   vector<string> b(n, string(n, '.'));
//                                  n rows, each a fresh copy of that string
//   b[r][c] = 'Q';                 row r, column c. b[r] is a string, and
//                                  indexing a string gives a char you can assign.
//   b.size() is the number of rows, b[0].size() the number of columns.
//
//   Note how the two-argument vector constructor works: vector<T> v(count, value)
//   fills count copies of value. It is the same constructor as vector<bool>
//   used(n, false) in exercise 46-1.

#include "check.h"

// Task: an n x n board of '.' with one 'Q' per row, queenCol[r] giving the
// column of the queen sitting in row r.
//   buildBoard(2, {1, 0}) -> [".Q", "Q."]
vector<string> buildBoard(int n, const vector<int>& queenCol) {
    // TODO: make the empty board, then drop one 'Q' per row
    // >>>
    vector<string> board(n, string(n, '.'));
    for (int r = 0; r < n; ++r) board[r][queenCol[r]] = 'Q';
    return board;
    // <<<
    // STUB: return {};
}

int main() {
    EXPECT_EQ(buildBoard(2, vector<int>({1, 0})), vector<string>({".Q", "Q."}));
    EXPECT_EQ(buildBoard(1, vector<int>({0})), vector<string>({"Q"}));
    EXPECT_EQ(buildBoard(4, vector<int>({1, 3, 0, 2})),
              vector<string>({".Q..", "...Q", "Q...", "..Q."}));
    CHECK_REPORT();
}
