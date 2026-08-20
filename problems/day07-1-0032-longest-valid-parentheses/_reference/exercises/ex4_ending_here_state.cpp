// Exercise 32-4  --  the "ending exactly here" state
//
// Today's tables were indexed by a prefix length or by a grid cell. There is a
// third shape, and it is the one that unlocks most 1-D array problems:
//
//     dp[i] == the answer for the piece that ENDS EXACTLY at index i
//
// The reason it works is that the piece ending at i either extends the piece
// ending at i-1 or starts fresh at i, and that is a decision about ONE cell. The
// final answer is then the best entry anywhere in dp, not dp[n-1] -- reading the
// last cell instead of the maximum is the standard way to get this family wrong.
//
// This exercise practises the shape on a harmless quantity: the longest strictly
// increasing block of neighbouring values ending at each index.
//
//     dp[0] = 1
//     dp[i] = dp[i-1] + 1   if v[i] > v[i-1]
//     dp[i] = 1             otherwise
//
// For [1, 3, 2, 4, 5] the table is [1, 2, 1, 2, 3].
//
// Exercise 5 states the real problem in exactly this shape, and the transition
// there is the same kind of one-cell decision, only with uglier index
// arithmetic.
//
// TIPS
//   int n = (int)v.size();
//   vector<int> dp(n, 1);          every entry is at least 1
//   if (v[i] > v[i - 1]) dp[i] = dp[i - 1] + 1;
//   An empty input returns an empty vector.

#include "check.h"

// Task: dp[i] = length of the longest strictly increasing run of neighbours that
// ends at index i.
//   runsEndingAt([1, 3, 2, 4, 5]) -> [1, 2, 1, 2, 3]
vector<int> runsEndingAt(const vector<int>& v) {
    // TODO: one pass, each cell decided from the cell before it
    // >>>
    int n = (int)v.size();
    vector<int> dp(n, 1);
    for (int i = 1; i < n; ++i) {
        if (v[i] > v[i - 1]) dp[i] = dp[i - 1] + 1;
    }
    return dp;
    // <<<
    // STUB: return {};
}

int main() {
    EXPECT_EQ(runsEndingAt({5}), vector<int>({1}));
    EXPECT_EQ(runsEndingAt({1, 2, 3}), vector<int>({1, 2, 3}));
    EXPECT_EQ(runsEndingAt({3, 2, 1}), vector<int>({1, 1, 1}));
    EXPECT_EQ(runsEndingAt({1, 3, 2, 4, 5}), vector<int>({1, 2, 1, 2, 3}));
    EXPECT_EQ(runsEndingAt({2, 2, 2}), vector<int>({1, 1, 1}));
    EXPECT_EQ(runsEndingAt({7, 8, 1, 2, 3, 0}), vector<int>({1, 2, 1, 2, 3, 1}));
    EXPECT_EQ(runsEndingAt({}), vector<int>());
    CHECK_REPORT();
}
