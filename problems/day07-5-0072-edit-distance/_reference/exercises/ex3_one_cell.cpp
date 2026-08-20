// Exercise 72-3  --  one cell, three candidate moves
//
// dp[i][j] compares word1's first i characters with word2's first j. Look only
// at the LAST character of each prefix and ask what the final operation of an
// optimal edit script was. There are exactly four possibilities, and each one
// leaves a strictly smaller subproblem, i.e. a cell that is already filled:
//
//   the two last characters are equal
//       nothing to pay, the rest of the work is dp[i-1][j-1].
//   replace word1's last character by word2's last character
//       cost 1, then dp[i-1][j-1] remains.
//   delete word1's last character
//       cost 1, then word1's first i-1 characters still face word2's first j:
//       dp[i-1][j].
//   insert word2's last character at the end of word1
//       cost 1, that character is now matched, and word1's first i characters
//       still face word2's first j-1: dp[i][j-1].
//
// So with diag = dp[i-1][j-1], up = dp[i-1][j], left = dp[i][j-1]:
//
//     equal characters -> diag
//     otherwise        -> 1 + min(diag, up, left)
//
// Note that the equal case takes diag OUTRIGHT and does not compare it with
// anything: matching for free can never be worse than paying for one of the
// others. Spend a minute on the delete/insert lines until you believe which
// index goes down; that pair is what people get backwards in this problem, and
// it stays backwards silently because the answer is still nearly right.
//
// TIPS
//   min(a, min(b, c))     three-way minimum, the portable spelling
//                         (min({a, b, c}) also works but needs the braces)
//   No container, no loop, four lines at most.

#include "check.h"

// Task: the value of one cell, given whether the two last characters match and
// the values of the three neighbouring cells.
//   cellCost(true, 2, 5, 5)  -> 2
//   cellCost(false, 3, 1, 4) -> 2
int cellCost(bool sameChar, int diag, int up, int left) {
    // TODO: the free match first, then one plus the best of the three
    // >>>
    if (sameChar) return diag;
    return 1 + min(diag, min(up, left));
    // <<<
    // STUB: return -1;
}

int main() {
    EXPECT_EQ(cellCost(true, 2, 5, 5), 2);
    EXPECT_EQ(cellCost(true, 0, 1, 1), 0);
    EXPECT_EQ(cellCost(true, 4, 0, 0), 4);
    EXPECT_EQ(cellCost(false, 2, 5, 5), 3);
    EXPECT_EQ(cellCost(false, 3, 1, 4), 2);
    EXPECT_EQ(cellCost(false, 3, 4, 1), 2);
    EXPECT_EQ(cellCost(false, 0, 0, 0), 1);
    EXPECT_EQ(cellCost(false, 5, 5, 5), 6);
    CHECK_REPORT();
}
