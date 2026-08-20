// Exercise 240-1  --  where to stand, and which way to move
//
// The matrix is sorted left-to-right along every row AND top-to-bottom along
// every column, but the rows are NOT one long sorted run (problem 74 had that
// extra guarantee, this one does not). So the flat binary search of problem 74
// is not available here.
//
// What IS available: pick the TOP-RIGHT cell as your standing point. From
// there, comparing it against the target always kills a whole line:
//
//   cell == target   found it
//   cell >  target   everything BELOW it in this column is even bigger, so the
//                    whole column is useless -> move one step LEFT
//   cell <  target   everything LEFT of it in this row is even smaller, so the
//                    whole row is useless -> move one step DOWN
//
// Every step deletes one full row or one full column, so at most m + n steps.
// The top-left corner has no such property (both moves increase), which is why
// the walk starts at the top right.
//
// TIPS
//   (int)matrix.size()        number of rows
//   (int)matrix[0].size()     number of columns; matrix[0] is a vector<int>
//   The (int) casts are not optional: size() is unsigned, and an unsigned 0
//   minus 1 is a gigantic positive number, not -1.

#include "check.h"

// Task 1: the column index of the top-right cell.
//   matrix = {{1,4,7},{2,5,8}}   startCol(matrix) -> 2
int startCol(const vector<vector<int>>& matrix) {
    // TODO: last column index
    // >>>
    return (int)matrix[0].size() - 1;
    // <<<
    // STUB: return -1;
}

// Task 2: standing on a cell holding `cur` and looking for `target`, which way
// do you go?  Return 0 when they are equal, -1 to move left, +1 to move down.
//   nextMove(15, 5) -> -1        nextMove(5, 5) -> 0        nextMove(2, 5) -> 1
int nextMove(int cur, int target) {
    // TODO: three-way comparison
    // >>>
    if (cur == target) return 0;
    if (cur > target) return -1;
    return 1;
    // <<<
    // STUB: return 7;
}

int main() {
    vector<vector<int>> m = {{1, 4, 7, 11, 15}, {2, 5, 8, 12, 19},
                             {3, 6, 9, 16, 22}, {10, 13, 14, 17, 24},
                             {18, 21, 23, 26, 30}};
    EXPECT_EQ(startCol(m), 4);

    vector<vector<int>> tall = {{1}, {2}, {3}};
    EXPECT_EQ(startCol(tall), 0);

    EXPECT_EQ(nextMove(15, 5), -1);
    EXPECT_EQ(nextMove(5, 5), 0);
    EXPECT_EQ(nextMove(2, 5), 1);
    EXPECT_EQ(nextMove(-7, -3), 1);
    EXPECT_EQ(nextMove(-3, -7), -1);
    CHECK_REPORT();
}
