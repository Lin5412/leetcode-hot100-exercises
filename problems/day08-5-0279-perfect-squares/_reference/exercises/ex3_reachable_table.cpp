// Exercise 279-3  --  the whole table: boundary at 0, then i ascending
//
// The two remaining decisions for a "sum up to n" table.
//
// Boundary. Cell 0 is the empty sum: zero terms, and it is always achievable.
// Every other cell reaches back to it, so it is the seed of the entire table.
// In the counting version of the problem that is best[0] = 0; in the reachability
// version below it is canMake[0] = true.
//
// Order. Cell i only ever reads cells i - step, and step >= 1, so every cell it
// reads has a smaller index. Filling i from 1 up to n is therefore legal. Note
// that this table is indexed by a VALUE, not by a position in some input array:
// its length is n + 1 and it exists even though there is no array to speak of.
//
// The question here is changed from "how few terms?" to "possible at all?", so
// that counting the terms stays yours to assemble. Same table, same order, same
// boundary, OR instead of min.
//
// TIPS
//   vector<bool> canMake(n + 1, false);      cells 0..n, hence n + 1 of them
//   canMake[0] = true;
//   for (int i = 1; i <= n; ++i) { ... }
//   for (int step : steps) { ... }
//   if (step <= i && canMake[i - step]) { canMake[i] = true; break; }
//   return canMake;
//   The result for n = 0 is a one-cell vector holding just the boundary.

#include "check.h"

// Task: which values from 0 to n can be written as a sum of the given steps,
// each usable any number of times?
//   reachable(6, {2, 3}) -> [true, false, true, true, true, true, true]
//   reachable(5, {2})    -> [true, false, true, false, true, false]
vector<bool> reachable(int n, const vector<int>& steps) {
    // TODO: seed cell 0, then let each cell look back one step at a time
    // >>>
    vector<bool> canMake(n + 1, false);
    canMake[0] = true;
    for (int i = 1; i <= n; ++i) {
        for (int step : steps) {
            if (step <= i && canMake[i - step]) {
                canMake[i] = true;
                break;
            }
        }
    }
    return canMake;
    // <<<
    // STUB: return {};
}

int main() {
    EXPECT_EQ(reachable(6, vector<int>({2, 3})),
              vector<bool>({true, false, true, true, true, true, true}));
    EXPECT_EQ(reachable(5, vector<int>({2})),
              vector<bool>({true, false, true, false, true, false}));
    EXPECT_EQ(reachable(3, vector<int>({5})),
              vector<bool>({true, false, false, false}));
    EXPECT_EQ(reachable(4, vector<int>({1})),
              vector<bool>({true, true, true, true, true}));
    EXPECT_EQ(reachable(7, vector<int>({4, 9})),
              vector<bool>({true, false, false, false, true, false, false, false}));

    // n = 0 still has the boundary cell, and it is true.
    EXPECT_EQ(reachable(0, vector<int>({2})), vector<bool>({true}));
    CHECK_REPORT();
}
