// Exercise 198-1  --  the physical shape of a one-dimensional DP table
//
// Today every problem is the same three decisions you met on problem 5:
//
//   state       one sentence saying what one cell of the table means
//   transition  which ALREADY FILLED cells the current cell is computed from
//   order       a loop order that fills a cell only after the cells it reads
//
// On problem 5 the table was two-dimensional. Today it is a plain vector, one
// cell per index of the input, and the loop order is simply "left to right".
// This exercise is only about the mechanics of that vector: allocate it, put the
// boundary value in cell 0 by hand, then let a loop fill cells 1..n-1, each one
// from the cell before it.
//
// The state here is deliberately trivial, so that nothing but the mechanics is
// being practised:
//
//     best[i] means "the largest value among nums[0..i]"
//
// and the transition is best[i] = max(best[i-1], nums[i]).
//
// TIPS
//   int n = (int)nums.size();        size() is unsigned; cast once, then use int
//   vector<int> best(n, 0);          n cells, every one initialised to 0
//   best[0] = nums[0];               the boundary: cell 0 has no predecessor
//   for (int i = 1; i < n; ++i)      note the start at 1, not 0
//   best[i] = max(best[i - 1], nums[i]);        max lives in <algorithm>
//   return best;                     returns a copy of the vector
//   v.back()                         the last element; only valid when !v.empty()
//   An empty input must give an empty table, and the loops already do that for
//   n == 0, as long as you do not touch nums[0] unguarded.

#include "check.h"

// Task 1: build the running-maximum table.
//   runningMax({3, 1, 5, 2, 9}) -> [3, 3, 5, 5, 9]
//   runningMax({})              -> []
vector<int> runningMax(const vector<int>& nums) {
    // TODO: allocate the table, set cell 0, then fill left to right
    // >>>
    int n = (int)nums.size();
    vector<int> best(n, 0);
    if (n == 0) return best;
    best[0] = nums[0];
    for (int i = 1; i < n; ++i) {
        best[i] = max(best[i - 1], nums[i]);
    }
    return best;
    // <<<
    // STUB: return {};
}

// Task 2: read the answer off a finished table. For this state the answer is the
// LAST cell, because cell n-1 already means "largest among everything". An empty
// table means there was no input, so report 0.
//   answerOf({3, 3, 5, 5, 9}) -> 9
//   answerOf({})              -> 0
int answerOf(const vector<int>& best) {
    // TODO: guard the empty case, then return the last cell
    // >>>
    if (best.empty()) return 0;
    return best.back();
    // <<<
    // STUB: return -1;
}

int main() {
    EXPECT_EQ(runningMax(vector<int>({3, 1, 5, 2, 9})), vector<int>({3, 3, 5, 5, 9}));
    EXPECT_EQ(runningMax(vector<int>({4})), vector<int>({4}));
    EXPECT_EQ(runningMax(vector<int>({-3, -1, -7})), vector<int>({-3, -1, -1}));
    EXPECT_EQ(runningMax(vector<int>({})), vector<int>({}));

    EXPECT_EQ(answerOf(vector<int>({3, 3, 5, 5, 9})), 9);
    EXPECT_EQ(answerOf(vector<int>({7})), 7);
    EXPECT_EQ(answerOf(vector<int>({})), 0);
    CHECK_REPORT();
}
