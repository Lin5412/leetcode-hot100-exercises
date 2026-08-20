// Exercise 70-2  --  recursion + a table = dynamic programming
//
// Exercise 1 is slow for one reason only: countWays(20) computes countWays(18)
// twice, countWays(17) three times, and so on. The fix is one sentence:
//
//     remember every answer the first time it is computed, and look it up after.
//
// That memo IS the DP table. Top-down (recursion + memo) and bottom-up (a loop
// filling an array, exercise 3) are the same table filled in a different order;
// people call the first one memoization and the second one tabulation, and both
// are "dynamic programming".
//
// The convention for "not computed yet" here is -1, because every real answer is
// at least 1. Check it, compute on a miss, store, return.
//
// TIPS
//   vector<int> memo(n + 1, -1);        n+1 slots, so index n is valid
//   if (memo[n] != -1) return memo[n];  the lookup, before any work
//   memo[n] = ...;                      store BEFORE returning
//   The wrapper below already builds the vector and hands it to you by
//   reference, so every recursive call writes into the same one. Passing it by
//   value instead would give each call its own copy and remember nothing.
//   Keep the base-case guard from exercise 1 ahead of the memo lookup for n <= 1.

#include "check.h"

// Task: same count as exercise 1, but each n is computed at most once.
//   solve(45, memo) -> 1836311903
int solve(int n, vector<int>& memo) {
    // TODO: base case, then lookup, then compute + store
    // >>>
    if (n <= 1) return 1;
    if (memo[n] != -1) return memo[n];
    memo[n] = solve(n - 1, memo) + solve(n - 2, memo);
    return memo[n];
    // <<<
    // STUB: return -1;
}

int climbMemo(int n) {
    vector<int> memo(n + 1, -1);
    return solve(n, memo);
}

int main() {
    EXPECT_EQ(climbMemo(1), 1);
    EXPECT_EQ(climbMemo(2), 2);
    EXPECT_EQ(climbMemo(3), 3);
    EXPECT_EQ(climbMemo(5), 8);
    EXPECT_EQ(climbMemo(10), 89);
    EXPECT_EQ(climbMemo(30), 1346269);
    EXPECT_EQ(climbMemo(45), 1836311903);
    EXPECT_EQ(climbMemo(0), 1);
    CHECK_REPORT();
}
