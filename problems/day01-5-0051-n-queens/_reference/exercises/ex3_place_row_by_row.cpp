// Exercise 51-3  --  the row-by-row walk
//
// Backtracking again, and the depth is the row index:
//
//   dfs(row):
//       if row == n:  the board is full, account for it; return
//       for col = 0 .. n-1:
//           if isAttacked(queenCol, col): skip
//           queenCol.push_back(col)     // choose
//           dfs(row + 1)                // explore
//           queenCol.pop_back()         // un-choose
//
// Note that `row` and `queenCol.size()` are always equal, so you could drop the
// parameter entirely. Keeping it is clearer; either version is fine.
//
// TIPS
//   Copy your isAttacked from exercise 2 into this file, it is already written for
//   you below so you only have to write the walk.
//   Counting instead of collecting keeps the exercise about the walk. The real
//   problem replaces ++total with "build the board of exercise 1 and store it".
//   Answers to check against: n=1 -> 1, n=2 -> 0, n=3 -> 0, n=4 -> 2,
//   n=5 -> 10, n=6 -> 4, n=8 -> 92.

#include "check.h"

bool isAttacked(const vector<int>& queenCol, int col) {
    int row = (int)queenCol.size();
    for (int r = 0; r < row; ++r) {
        if (queenCol[r] == col) return true;
        if (abs(row - r) == abs(col - queenCol[r])) return true;
    }
    return false;
}

// Task: how many ways can n queens be placed on an n x n board without any two
// attacking each other?
int countNQueens(int n) {
    // TODO: walk row by row, skipping attacked columns
    // >>>
    vector<int> queenCol;
    int total = 0;
    function<void(int)> dfs = [&](int row) {
        if (row == n) {
            ++total;
            return;
        }
        for (int col = 0; col < n; ++col) {
            if (isAttacked(queenCol, col)) continue;
            queenCol.push_back(col);
            dfs(row + 1);
            queenCol.pop_back();
        }
    };
    dfs(0);
    return total;
    // <<<
    // STUB: return -1;
}

int main() {
    EXPECT_EQ(countNQueens(1), 1);
    EXPECT_EQ(countNQueens(2), 0);
    EXPECT_EQ(countNQueens(3), 0);
    EXPECT_EQ(countNQueens(4), 2);
    EXPECT_EQ(countNQueens(5), 10);
    EXPECT_EQ(countNQueens(6), 4);
    EXPECT_EQ(countNQueens(8), 92);
    CHECK_REPORT();
}
