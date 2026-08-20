// Exercise 64-1  --  a boundary that is not a constant
//
// #62's edges were all 1 because there is exactly one route along them. Here the
// edges carry a COST, and there is still exactly one route along them, so the
// boundary value is the sum of everything passed so far:
//
//     dp[0][j] = grid[0][0] + grid[0][1] + ... + grid[0][j]
//     dp[i][0] = grid[0][0] + grid[1][0] + ... + grid[i][0]
//
// That is a running (prefix) sum, and it is worth having as a reflex on its own:
// out[k] = out[k-1] + v[k], with out[0] = v[0]. It shows up again in the
// subarray problems later in the plan.
//
// TIPS
//   int n = (int)v.size();
//   vector<int> out(n, 0);              same length as the input
//   out[0] = v[0];                      only if n > 0 -- guard the empty input
//   out[k] = out[k - 1] + v[k];
//   An empty input must return an empty vector, not crash.

#include "check.h"

// Task: the running sums of v.
//   runningSums([1, 3, 1]) -> [1, 4, 5]
vector<int> runningSums(const vector<int>& v) {
    // TODO: first entry copied, every later entry adds to the one before it
    // >>>
    int n = (int)v.size();
    vector<int> out(n, 0);
    for (int k = 0; k < n; ++k) {
        out[k] = v[k];
        if (k > 0) out[k] += out[k - 1];
    }
    return out;
    // <<<
    // STUB: return {};
}

int main() {
    EXPECT_EQ(runningSums({5}), vector<int>({5}));
    EXPECT_EQ(runningSums({1, 3, 1}), vector<int>({1, 4, 5}));
    EXPECT_EQ(runningSums({1, 2, 3, 4}), vector<int>({1, 3, 6, 10}));
    EXPECT_EQ(runningSums({4, 0, 0, 7}), vector<int>({4, 4, 4, 11}));
    EXPECT_EQ(runningSums({1, 1, 4}), vector<int>({1, 2, 6}));
    EXPECT_EQ(runningSums({}), vector<int>());
    CHECK_REPORT();
}
