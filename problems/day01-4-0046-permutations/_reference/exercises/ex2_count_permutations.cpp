// Exercise 46-2  --  the permutation walk, counting only
//
// Same skeleton as always, with the flags of exercise 1 doing the filtering:
//
//   dfs(depth):
//       if depth == n:  one full permutation is on the table; account for it
//       for i = 0 .. n-1:
//           if used[i]: skip
//           used[i] = true;   dfs(depth + 1);   used[i] = false;
//
// Counting instead of collecting keeps this exercise about the walk alone. The
// real problem changes exactly one line: instead of ++total it stores a
// snapshot of the path, so you also have to push_back / pop_back the value
// next to the flag.
//
// TIPS
//   The count for n distinct elements is n!, so countPermutations of a 4
//   element array must return 24. Use that to sanity check yourself.
//   You do not even need the values here, only how many there are, so a plain
//   int n is enough as input.

#include "check.h"

// Task: how many complete permutations does the walk above visit?
//   countPermutations(1) -> 1
//   countPermutations(3) -> 6
int countPermutations(int n) {
    // TODO: walk with a used array, count the leaves at depth == n
    // >>>
    vector<bool> used(n, false);
    int total = 0;
    function<void(int)> dfs = [&](int depth) {
        if (depth == n) {
            ++total;
            return;
        }
        for (int i = 0; i < n; ++i) {
            if (used[i]) continue;
            used[i] = true;
            dfs(depth + 1);
            used[i] = false;
        }
    };
    dfs(0);
    return total;
    // <<<
    // STUB: return -1;
}

int main() {
    EXPECT_EQ(countPermutations(1), 1);
    EXPECT_EQ(countPermutations(2), 2);
    EXPECT_EQ(countPermutations(3), 6);
    EXPECT_EQ(countPermutations(4), 24);
    EXPECT_EQ(countPermutations(6), 720);
    CHECK_REPORT();
}
