// Exercise 54-1  --  walk one row segment or one column segment, in either direction
//
// A spiral is nothing but four straight walks repeated. Each walk fixes one
// index and moves the other:
//
//   along a row     the row index is fixed, the column index moves
//   along a column  the column index is fixed, the row index moves
//
// and each of them happens once left-to-right / top-to-bottom and once the
// other way round. Getting "which index moves" and "which way it moves" right
// is the whole of problem 54; the rest is bookkeeping.
//
// TIPS
//   Both ends are INCLUSIVE here, and `from` may be larger than `to`, which
//   means walk backwards. One loop handles both directions:
//
//       int step = (from <= to) ? 1 : -1;
//       for (int i = from; i != to + step; i += step) {
//           out.push_back(...);
//       }
//
//   `cond ? a : b` is the conditional operator: it evaluates to a when cond is
//   true and to b otherwise. `i != to + step` is the stop test that works for
//   both directions -- with step = 1 it stops one past `to`, with step = -1 it
//   stops one before it.
//
//   vector<int> out;      out.push_back(x);      matrix[r][c]

#include "check.h"

// Task 1: the values of row `row`, from column `from` to column `to`, inclusive.
//   matrix = {{1,2,3},{4,5,6},{7,8,9}}
//   rowSegment(matrix, 0, 0, 2) -> [1, 2, 3]
//   rowSegment(matrix, 2, 2, 0) -> [9, 8, 7]
vector<int> rowSegment(const vector<vector<int>>& matrix, int row, int from, int to) {
    // TODO: fix the row, move the column
    // >>>
    vector<int> out;
    int step = (from <= to) ? 1 : -1;
    for (int c = from; c != to + step; c += step) {
        out.push_back(matrix[row][c]);
    }
    return out;
    // <<<
    // STUB: return {};
}

// Task 2: the values of column `col`, from row `from` to row `to`, inclusive.
//   colSegment(matrix, 2, 0, 2) -> [3, 6, 9]
//   colSegment(matrix, 0, 2, 0) -> [7, 4, 1]
vector<int> colSegment(const vector<vector<int>>& matrix, int col, int from, int to) {
    // TODO: fix the column, move the row
    // >>>
    vector<int> out;
    int step = (from <= to) ? 1 : -1;
    for (int r = from; r != to + step; r += step) {
        out.push_back(matrix[r][col]);
    }
    return out;
    // <<<
    // STUB: return {};
}

int main() {
    vector<vector<int>> m = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    EXPECT_EQ(rowSegment(m, 0, 0, 2), vector<int>({1, 2, 3}));
    EXPECT_EQ(rowSegment(m, 2, 2, 0), vector<int>({9, 8, 7}));
    EXPECT_EQ(rowSegment(m, 1, 1, 1), vector<int>({5}));
    EXPECT_EQ(rowSegment(m, 1, 2, 1), vector<int>({6, 5}));
    EXPECT_EQ(colSegment(m, 2, 0, 2), vector<int>({3, 6, 9}));
    EXPECT_EQ(colSegment(m, 0, 2, 0), vector<int>({7, 4, 1}));
    EXPECT_EQ(colSegment(m, 1, 1, 1), vector<int>({5}));

    vector<vector<int>> wide = {{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}};
    EXPECT_EQ(rowSegment(wide, 2, 3, 0), vector<int>({12, 11, 10, 9}));
    EXPECT_EQ(colSegment(wide, 3, 0, 2), vector<int>({4, 8, 12}));
    CHECK_REPORT();
}
