// Exercise 198-4  --  throwing the table away and keeping two variables
//
// A transition that only ever reads best[i-1] and best[i-2] never looks further
// back than two cells. The other n-2 cells are dead weight, so the whole table
// can be replaced by two ints that slide forward one step per round. The table
// version stays the one to write first (it is easier to debug and easier to
// print), but the rolling version is worth being able to produce on demand: it
// turns O(n) extra space into O(1).
//
// The only thing to be careful about is the order of the two updates. Compute
// the new cell into a THIRD variable first, then shift:
//
//     int here = ...something using twoBack and oneBack...;
//     twoBack = oneBack;
//     oneBack = here;
//
// Assigning oneBack before twoBack has copied it destroys the value you still
// need. This is the same mistake as swapping two variables without a temporary.
//
// The recurrence practised here is NOT the robber one, so that the original
// problem stays yours to assemble. A staircase charges cost[i] to stand on step
// i, and from a step you may have arrived from one or two steps below:
//
//     f[0] = cost[0]
//     f[1] = cost[1]
//     f[i] = cost[i] + min(f[i-1], f[i-2])
//
// Same two-cells-back shape, min instead of max, and the current value is added
// unconditionally instead of being chosen.
//
// TIPS
//   int n = (int)cost.size();
//   if (n == 0) return 0;
//   if (n == 1) return cost[0];
//   int twoBack = cost[0];
//   int oneBack = cost[1];
//   for (int i = 2; i < n; ++i) { ... }
//   int here = cost[i] + min(twoBack, oneBack);
//   return oneBack;                  after the loop oneBack holds f[n-1]
//   Solve it with these two variables only. Declaring a vector here defeats the
//   point of the exercise.

#include "check.h"

// Task: the cheapest total cost of standing on the LAST step.
//   minCostToLast({10, 15, 20}) -> 30      20 + min(10, 15)
//   minCostToLast({5, 2})       -> 2       f[1] is just cost[1]
int minCostToLast(const vector<int>& cost) {
    // TODO: two rolling ints, no table
    // >>>
    int n = (int)cost.size();
    if (n == 0) return 0;
    if (n == 1) return cost[0];
    int twoBack = cost[0];
    int oneBack = cost[1];
    for (int i = 2; i < n; ++i) {
        int here = cost[i] + min(twoBack, oneBack);
        twoBack = oneBack;
        oneBack = here;
    }
    return oneBack;
    // <<<
    // STUB: return -1;
}

int main() {
    EXPECT_EQ(minCostToLast(vector<int>({10, 15, 20})), 30);
    EXPECT_EQ(minCostToLast(vector<int>({5, 2})), 2);
    EXPECT_EQ(minCostToLast(vector<int>({7})), 7);
    EXPECT_EQ(minCostToLast(vector<int>({1, 100, 1, 1, 1, 100, 1, 1, 100, 1})), 6);
    EXPECT_EQ(minCostToLast(vector<int>({1, 2, 3, 4})), 6);
    EXPECT_EQ(minCostToLast(vector<int>({})), 0);
    CHECK_REPORT();
}
