// Exercise 51-2  --  does a new queen collide with the ones already placed?
//
// We place queens one row at a time, top to bottom, so `queenCol` holds the
// columns chosen for rows 0, 1, ... queenCol.size()-1, and the new queen goes
// in row queenCol.size(). Two queens on different rows attack each other when
//   - they share a column:      c1 == c2
//   - they share a diagonal:    |r1 - r2| == |c1 - c2|
// Row conflicts are impossible by construction, one queen per row.
//
// TIPS
//   abs(x)                    absolute value of an int, from <cstdlib>
//   (int)queenCol.size()      the row the new queen would occupy
//   Loop over the placed rows r = 0 .. queenCol.size()-1 and test the two
//   conditions against queenCol[r]. Return true as soon as one fires.
//
//   Worth knowing, but not needed here: |r1-r2| == |c1-c2| is the same as
//   r1-c1 == r2-c2 (one diagonal) or r1+c1 == r2+c2 (the other). That identity
//   is what lets people replace this scan with three boolean arrays for an O(1)
//   test. The scan below is O(n) per placement, which is plenty fast for n <= 9.

#include "check.h"

// Task: would a queen at (row = queenCol.size(), col) be attacked by any queen
// already in queenCol?
//   isAttacked({}, 0)     -> false    (empty board, nothing attacks)
//   isAttacked({1}, 1)    -> true     (same column)
//   isAttacked({1}, 0)    -> true     (diagonal: rows 0 and 1, cols 1 and 0)
//   isAttacked({1}, 3)    -> false
bool isAttacked(const vector<int>& queenCol, int col) {
    // TODO: compare against every queen already placed
    // >>>
    int row = (int)queenCol.size();
    for (int r = 0; r < row; ++r) {
        if (queenCol[r] == col) return true;
        if (abs(row - r) == abs(col - queenCol[r])) return true;
    }
    return false;
    // <<<
    // STUB: return true;
}

int main() {
    EXPECT_FALSE(isAttacked(vector<int>({}), 0));
    EXPECT_FALSE(isAttacked(vector<int>({}), 3));
    EXPECT_TRUE(isAttacked(vector<int>({1}), 1));
    EXPECT_TRUE(isAttacked(vector<int>({1}), 0));
    EXPECT_TRUE(isAttacked(vector<int>({1}), 2));
    EXPECT_FALSE(isAttacked(vector<int>({1}), 3));
    EXPECT_FALSE(isAttacked(vector<int>({1, 3}), 0));
    EXPECT_TRUE(isAttacked(vector<int>({1, 3}), 1));
    CHECK_REPORT();
}
