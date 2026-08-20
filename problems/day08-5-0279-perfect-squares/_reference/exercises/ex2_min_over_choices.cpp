// Exercise 279-2  --  a cell that is a minimum over many choices
//
// State:
//
//     best[i] means "the fewest perfect squares that add up to exactly i"
//
// The transition asks about the LAST square used. If i is written as a sum of
// squares, one of them is the last one, say q; strip it off and what remains is
// a sum for i - q, and it had better be the cheapest such sum. So:
//
//     best[i] = 1 + min over every square q <= i of best[i - q]
//
// The robber had two candidates, word break had up to i of them, this one has
// about sqrt(i). The shape is always the same: enumerate the last step, look up
// the already-known cell it leaves behind, take the best.
//
// "Any square may be used any number of times" needs no extra machinery at all,
// because best[i - q] is itself allowed to use q again. That is what makes this
// a complete-knapsack problem rather than a pick-each-item-once one; problem 322
// is the same mould with coins instead of squares.
//
// This exercise fills one cell with the earlier cells handed to you, so there is no
// table and no order to worry about yet.
//
// TIPS
//   int res = INT_MAX;                  a starting value nothing can beat
//   for (int q : squares) { ... }       range-for over the given vector
//   if (q > i) continue;                a square larger than i cannot be last
//   res = min(res, best[i - q] + 1);
//   return res;
//   `best` here holds exactly the cells 0..i-1, so best[i - q] is always in
//   range once q <= i is checked -- and note q >= 1, so i - q < i always.
//   1 is a perfect square, so for i >= 1 at least one choice always exists and
//   res never stays at INT_MAX in this problem.

#include "check.h"

// Task: the value of cell i, given every earlier cell.
//   squares = {1, 4, 9}, best = [0, 1, 2, 3, 1, 2, 3, 4, 2, 1, 2, 3]
//   cellFrom(12, squares, best) -> 3      12 = 4 + 4 + 4, i.e. best[8] + 1
int cellFrom(int i, const vector<int>& squares, const vector<int>& best) {
    // TODO: try every square as the last one, keep the cheapest
    // >>>
    int res = INT_MAX;
    for (int q : squares) {
        if (q > i) continue;
        res = min(res, best[i - q] + 1);
    }
    return res;
    // <<<
    // STUB: return -1;
}

int main() {
    vector<int> squares = {1, 4, 9};
    vector<int> best12 = {0, 1, 2, 3, 1, 2, 3, 4, 2, 1, 2, 3};
    EXPECT_EQ(cellFrom(12, squares, best12), 3);
    EXPECT_EQ(cellFrom(9, squares, vector<int>({0, 1, 2, 3, 1, 2, 3, 4, 2})), 1);
    EXPECT_EQ(cellFrom(8, squares, vector<int>({0, 1, 2, 3, 1, 2, 3, 4})), 2);

    vector<int> small = {1, 4};
    EXPECT_EQ(cellFrom(4, small, vector<int>({0, 1, 2, 3})), 1);
    EXPECT_EQ(cellFrom(7, small, vector<int>({0, 1, 2, 3, 1, 2, 3})), 4);
    EXPECT_EQ(cellFrom(1, vector<int>({1}), vector<int>({0})), 1);

    // Every square is larger than i, so no choice exists at all and the starting
    // value survives. The real table never hits this case, because 1 is a square.
    EXPECT_EQ(cellFrom(2, vector<int>({4, 9}), vector<int>({0, 1})), INT_MAX);
    CHECK_REPORT();
}
