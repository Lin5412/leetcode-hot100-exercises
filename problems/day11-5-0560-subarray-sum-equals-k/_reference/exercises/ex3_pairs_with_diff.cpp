// Exercise 560-3  --  count pairs in ONE pass with a running counter
//
// The pattern this exercise teaches is the whole trick of #560 itself, so
// it is worth getting into your fingers:
//
//   for each j from left to right:
//       the partners of j are the values seen STRICTLY BEFORE j
//       ask the counter how many of them equal (what j needs)
//       then record v[j] itself in the counter
//
// Asking before recording is what keeps i < j honest. Swap the two lines and an
// element pairs with itself.
//
// TIPS -- everything you need is in exercise 2:
//   unordered_map<int, int> seen;
//   if (seen.count(want)) total += seen.at(want);      or:  total += seen[want];
//   ++seen[v[j]];
//   The count can exceed what an int comfortably holds only for much bigger inputs;
//   int is fine here.

#include "check.h"

// Task: count the pairs of indices (i, j) with i < j and v[j] - v[i] == d.
// Values repeat, so you must count OCCURRENCES, not distinct values.
//   countPairsWithDiff({1, 2, 3}, 1) -> 2      (0,1) and (1,2)
//   countPairsWithDiff({1, 1, 1}, 0) -> 3      (0,1), (0,2) and (1,2)
//   countPairsWithDiff({1, 2, 3}, 9) -> 0
int countPairsWithDiff(const vector<int>& v, int d) {
    // TODO: one pass, ask the counter first, record afterwards
    // >>>
    unordered_map<int, int> seen;
    int total = 0;
    for (int x : v) {
        int want = x - d;
        if (seen.count(want)) total += seen.at(want);
        ++seen[x];
    }
    return total;
    // <<<
    // STUB: return -1;
}

int main() {
    vector<int> a({1, 2, 3});
    EXPECT_EQ(countPairsWithDiff(a, 1), 2);
    EXPECT_EQ(countPairsWithDiff(a, 2), 1);
    EXPECT_EQ(countPairsWithDiff(a, 9), 0);

    vector<int> b({1, 1, 1});
    EXPECT_EQ(countPairsWithDiff(b, 0), 3);

    vector<int> c({0, 3, 0, 3, 0});
    EXPECT_EQ(countPairsWithDiff(c, 3), 3);
    EXPECT_EQ(countPairsWithDiff(c, -3), 3);

    vector<int> single({7});
    EXPECT_EQ(countPairsWithDiff(single, 0), 0);
    CHECK_REPORT();
}
