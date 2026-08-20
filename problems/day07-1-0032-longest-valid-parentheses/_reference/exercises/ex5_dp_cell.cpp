// Exercise 32-5  --  the real DP transition of this problem, one cell only
//
// This is the hardest single cell in the plan so far, so it gets a exercise of its
// own and you only have to write ONE cell: dp[0..i-1] are handed to you already
// correct.
//
// State, in exercise 4's shape:
//
//     dp[i] == the length of the longest VALID substring that ends at index i
//
// Case analysis on s[i]:
//
//   s[i] == '('      dp[i] = 0. Nothing valid can end on an opening bracket.
//
//   i == 0           dp[i] = 0. A lone ')' at the front matches nothing.
//
//   s[i-1] == '('    the pair "()" closes right here, and whatever valid block
//                    ended just before that pair (dp[i-2]) glues on:
//                        dp[i] = 2 + dp[i-2]
//                    with dp[i-2] read as 0 when i < 2.
//
//   s[i-1] == ')'    a valid block of length dp[i-1] ends at i-1. Our ')' must
//                    match the character just BEFORE that whole block, at
//                        k = i - dp[i-1] - 1
//                    If k is still inside the string and s[k] == '(', the two of
//                    them wrap the block:
//                        dp[i] = dp[i-1] + 2 + dp[k-1]
//                    where dp[k-1] is the valid block ending just before k, read
//                    as 0 when k < 1. If k is out of range or holds ')', nothing
//                    valid ends at i, so dp[i] = 0.
//
// Work "(())" and "()(())" through by hand before writing code; the second one
// is where the dp[k-1] term earns its keep (it turns 2+2 into 6).
//
// TIPS
//   s[i], s[i - 1], s[k]                 plain indexing
//   dp[i - 2], dp[i - 1], dp[k - 1]      only indices SMALLER than i are filled
//   Guard every subtraction before using it as an index. The three guards are
//   i >= 1, i >= 2 and k >= 1, plus k >= 0 before touching s[k].
//   Nothing else: no container, no loop.

#include "check.h"

// Task: the value of dp[i], given the string and the correct dp values at all
// indices smaller than i. Entries at index i and beyond are filled with -1 in
// the tests, so reading them gets you nowhere.
//   validEndingAt("(()", 2, {0, 0, -1})           -> 2
//   validEndingAt("()(())", 5, {0, 2, 0, 0, 2, -1}) -> 6
int validEndingAt(const string& s, int i, const vector<int>& dp) {
    // TODO: the four cases above, each with its guards
    // >>>
    if (s[i] == '(') return 0;
    if (i == 0) return 0;
    if (s[i - 1] == '(') {
        return 2 + (i >= 2 ? dp[i - 2] : 0);
    }
    int k = i - dp[i - 1] - 1;
    if (k >= 0 && s[k] == '(') {
        return dp[i - 1] + 2 + (k >= 1 ? dp[k - 1] : 0);
    }
    return 0;
    // <<<
    // STUB: return -1;
}

int main() {
    vector<int> a = {0, 0, -1};
    EXPECT_EQ(validEndingAt("(()", 2, a), 2);
    EXPECT_EQ(validEndingAt("(()", 1, a), 0);

    vector<int> b = {0, 0, 2, 0, -1, -1};
    EXPECT_EQ(validEndingAt(")()())", 4, b), 4);

    vector<int> c = {0, 0, 2, 0, 4, -1};
    EXPECT_EQ(validEndingAt(")()())", 5, c), 0);
    EXPECT_EQ(validEndingAt("(()())", 5, c), 6);

    vector<int> d = {0, 2, 0, 0, 2, -1};
    EXPECT_EQ(validEndingAt("()(())", 5, d), 6);

    vector<int> e = {0, 0, 2, 4, 0, -1};
    EXPECT_EQ(validEndingAt("(())()", 5, e), 6);

    vector<int> f = {-1, -1};
    EXPECT_EQ(validEndingAt(")(", 0, f), 0);
    EXPECT_EQ(validEndingAt("()", 0, f), 0);

    vector<int> g = {0, -1};
    EXPECT_EQ(validEndingAt("()", 1, g), 2);
    EXPECT_EQ(validEndingAt("))", 1, g), 0);
    CHECK_REPORT();
}
