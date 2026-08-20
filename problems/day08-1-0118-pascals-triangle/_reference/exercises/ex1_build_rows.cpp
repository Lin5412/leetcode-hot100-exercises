// Exercise 118-1  --  building a vector of vectors, one row at a time
//
// The answer to this problem is a vector<vector<int>>: a list whose elements are
// themselves lists of different lengths. Nothing algorithmic here, this exercise is
// only about assembling that shape without fighting the syntax.
//
// The pattern for every "return a list of rows" problem is the same three lines:
// declare the result empty, build one row, push it in. push_back COPIES the row,
// so the local row variable can be rebuilt and pushed again in the next round.
//
// TIPS
//   vector<vector<int>> res;               starts empty, no size given
//   vector<int> row(len, 1);               len copies of the value 1
//   res.push_back(row);                    appends a copy of row
//   (int)res.size()                        number of rows so far
//   Row i (counting from 0) of Pascal's triangle has i + 1 entries.

#include "check.h"

// Task: return `rows` rows, where row i consists of i + 1 copies of 1.
//   onesRows(3) -> [[1], [1, 1], [1, 1, 1]]
//   onesRows(0) -> []
vector<vector<int>> onesRows(int rows) {
    // TODO: build each row and push it into the result
    // >>>
    vector<vector<int>> res;
    for (int i = 0; i < rows; ++i) {
        vector<int> row(i + 1, 1);
        res.push_back(row);
    }
    return res;
    // <<<
    // STUB: return {};
}

int main() {
    EXPECT_EQ(onesRows(1), vector<vector<int>>({{1}}));
    EXPECT_EQ(onesRows(2), vector<vector<int>>({{1}, {1, 1}}));
    EXPECT_EQ(onesRows(3), vector<vector<int>>({{1}, {1, 1}, {1, 1, 1}}));
    EXPECT_EQ((int)onesRows(30).size(), 30);
    EXPECT_EQ(onesRows(0), vector<vector<int>>());
    CHECK_REPORT();
}
