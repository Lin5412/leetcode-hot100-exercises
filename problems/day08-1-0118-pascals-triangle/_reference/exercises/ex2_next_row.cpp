// Exercise 118-2  --  one transition, from a whole row to the next whole row
//
// Every DP so far had a cell as its state. Here it is convenient to treat a
// whole ROW as the state, because row i+1 is computed from row i alone and
// nothing older is ever needed:
//
//     next[0] = 1                       first entry of every row
//     next[last] = 1                    last entry of every row
//     next[j] = row[j-1] + row[j]       everything in between
//
// The two 1s at the ends are the base case: those entries have only one number
// above them, not two, so the sum rule does not apply and they are defined
// directly. Getting the index range right is the whole exercise. row has n
// entries, next has n + 1, and the inner entries of next are the ones with a
// left AND a right parent, i.e. j from 1 to n - 1.
//
// Defining the successor of the EMPTY row to be [1] makes the function total:
// the caller can then start from nothing and never special-case the first row.
//
// TIPS
//   int n = (int)row.size();
//   vector<int> out(n + 1, 1);          already filled with 1, so the two ends
//                                       are done and only the middle is left
//   out[j] = row[j - 1] + row[j];
//   Careful with size(): it is unsigned, so cast it to int once at the top and
//   compare ints with ints. `for (int j = 1; j < n; ++j)` covers the middle.

#include "check.h"

// Task: given one row of Pascal's triangle, return the next one.
//   nextRow([1, 3, 3, 1]) -> [1, 4, 6, 4, 1]
//   nextRow([])           -> [1]
vector<int> nextRow(const vector<int>& row) {
    // TODO: ends are 1, the middle is a sum of two neighbours above
    // >>>
    int n = (int)row.size();
    vector<int> out(n + 1, 1);
    for (int j = 1; j < n; ++j) {
        out[j] = row[j - 1] + row[j];
    }
    return out;
    // <<<
    // STUB: return {};
}

int main() {
    EXPECT_EQ(nextRow({1}), vector<int>({1, 1}));
    EXPECT_EQ(nextRow({1, 1}), vector<int>({1, 2, 1}));
    EXPECT_EQ(nextRow({1, 2, 1}), vector<int>({1, 3, 3, 1}));
    EXPECT_EQ(nextRow({1, 3, 3, 1}), vector<int>({1, 4, 6, 4, 1}));
    EXPECT_EQ(nextRow({1, 4, 6, 4, 1}), vector<int>({1, 5, 10, 10, 5, 1}));
    EXPECT_EQ(nextRow({}), vector<int>({1}));
    CHECK_REPORT();
}
