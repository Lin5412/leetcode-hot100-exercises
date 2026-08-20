// Exercise 118-3  --  the same transition done in place, and why the direction
//                   of the loop is suddenly load bearing
//
// Exercise 2 wrote the new row into a fresh vector. It can also be done inside the
// old one: append a 1 at the end, then walk the interior entries adding the
// neighbour on the left.
//
//     row.push_back(1);
//     ... row[j] += row[j - 1] ...
//
// Now the loop direction decides whether the code is right. row[j - 1] must be
// the OLD value (from the previous row), and once you have written row[j-1] it
// is a new value. So:
//
//     j decreasing (right to left):  row[j-1] has not been touched yet.  Correct.
//     j increasing (left to right):  row[j-1] was overwritten one step ago,
//                                    and the numbers quietly become nonsense.
//
// Run the wrong direction on [1, 2, 1] once on paper. This is not a Pascal
// quirk: "in-place DP, iterate away from the cells you read" is exactly the rule
// that decides the loop direction in the knapsack family later on, and it is the
// reason #62 exercise 3 may go left to right (it WANTS the already-updated
// neighbour). The habit to build: name the cells you read, then pick a direction
// that keeps them old (or new) on purpose.
//
// The new last entry is 1 and the first entry stays 1, so only indices
// 1 .. size-2 of the enlarged row are updated.
//
// TIPS
//   row.push_back(1);                    row is taken BY VALUE, so writing to it
//                                        does not disturb the caller
//   int n = (int)row.size();             call it AFTER the push_back
//   row[j] += row[j - 1];
//   for (int j = n - 2; j >= 1; --j)     right to left, skipping both ends

#include "check.h"

// Task: same result as exercise 2's nextRow, but computed inside the row itself.
//   bumpRow([1, 3, 3, 1]) -> [1, 4, 6, 4, 1]
vector<int> bumpRow(vector<int> row) {
    // TODO: append a 1, then update the interior from right to left
    // >>>
    row.push_back(1);
    int n = (int)row.size();
    for (int j = n - 2; j >= 1; --j) {
        row[j] += row[j - 1];
    }
    return row;
    // <<<
    // STUB: return row;
}

int main() {
    EXPECT_EQ(bumpRow({1}), vector<int>({1, 1}));
    EXPECT_EQ(bumpRow({1, 1}), vector<int>({1, 2, 1}));
    EXPECT_EQ(bumpRow({1, 2, 1}), vector<int>({1, 3, 3, 1}));
    EXPECT_EQ(bumpRow({1, 3, 3, 1}), vector<int>({1, 4, 6, 4, 1}));
    EXPECT_EQ(bumpRow({1, 4, 6, 4, 1}), vector<int>({1, 5, 10, 10, 5, 1}));
    EXPECT_EQ(bumpRow({1, 5, 10, 10, 5, 1}),
              vector<int>({1, 6, 15, 20, 15, 6, 1}));
    EXPECT_EQ(bumpRow({}), vector<int>({1}));
    CHECK_REPORT();
}
