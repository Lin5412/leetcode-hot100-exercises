// Exercise 739-3  --  an answer array that gets filled out of order
//
// Most loops you have written so far compute answer[i] while standing at i.
// A monotonic stack does not: standing at day i you learn the answer of some
// EARLIER day j that you popped. So the answer array is written in a scattered
// order, and the entries nobody ever writes must already hold the right
// default -- here 0, meaning "no warmer day exists".
//
// TIPS
//   vector<int> res(n, 0);     n elements, every one of them 0
//   vector<int> res(n);        same thing for int (a vector value-initialises),
//                              but writing the 0 out says what you mean
//   res[p] = x;                plain assignment, no push_back involved
//   The size is fixed up front, so nothing here appends or resizes.

#include "check.h"

// Task: return a vector of length n that is 0 everywhere except that for every
// k, position pos[k] holds val[k]. pos and val always have the same length and
// every pos[k] is a valid index.
//   scatter(5, {0, 3}, {9, 7}) -> [9, 0, 0, 7, 0]
//   scatter(3, {}, {})         -> [0, 0, 0]
vector<int> scatter(int n, const vector<int>& pos, const vector<int>& val) {
    // TODO: start from an all-zero vector of length n, then write the pairs in
    // >>>
    vector<int> res(n, 0);
    for (int k = 0; k < (int)pos.size(); ++k) res[pos[k]] = val[k];
    return res;
    // <<<
    // STUB: return {};
}

int main() {
    EXPECT_EQ(scatter(5, vector<int>({0, 3}), vector<int>({9, 7})),
              vector<int>({9, 0, 0, 7, 0}));
    EXPECT_EQ(scatter(3, vector<int>({}), vector<int>({})),
              vector<int>({0, 0, 0}));
    EXPECT_EQ(scatter(4, vector<int>({3, 2, 1, 0}), vector<int>({1, 2, 3, 4})),
              vector<int>({4, 3, 2, 1}));
    EXPECT_EQ(scatter(1, vector<int>({0}), vector<int>({5})), vector<int>({5}));
    CHECK_REPORT();
}
