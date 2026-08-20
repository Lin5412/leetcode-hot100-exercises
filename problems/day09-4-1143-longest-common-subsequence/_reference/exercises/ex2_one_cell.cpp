// Exercise 1143-2  --  the state, the +1 offset, and one cell's transition
//
// STATE:
//
//     dp[i][j] == the LCS length of the FIRST i characters of text1
//                 and the FIRST j characters of text2
//
// Note "first i characters", not "up to index i". That is the +1 offset trick
// you already met in the grid DPs: the table has (n+1) rows and (m+1) columns,
// row 0 and column 0 mean "an empty prefix" and are all zeros, and the character
// that row i is about is text1[i - 1], NOT text1[i]. Paying one extra row and
// column buys you a base case that needs no code at all.
//
// TRANSITION for dp[i][j], i.e. for the pair of characters a = text1[i-1] and
// b = text2[j-1]:
//   a == b   ->  match them and drop both: dp[i-1][j-1] + 1
//   a != b   ->  they cannot both stay, so drop one of them and take the better
//                of the two results: max(dp[i-1][j], dp[i][j-1])
//
// When a == b there is no need to also consider dropping one of them; matching
// two equal characters is never worse. (That is worth one minute of thought, it
// is the only non-mechanical step in this problem.)
//
// TIPS
//   if (a == b) return diag + 1;
//   return max(up, left);
//       max lives in <algorithm>, already included through check.h; both
//       arguments must be the same type (two ints here).
//   diag stands for dp[i-1][j-1], up for dp[i-1][j], left for dp[i][j-1].
//   In exercise 3 and in the solution you read those three out of the table
//   yourself; here they are handed to you.

#include "check.h"

// Task: return the value of one dp cell.
//   cellValue('c', 'c', 1, 2, 2) -> 2      equal chars: diag + 1
//   cellValue('b', 'c', 1, 2, 1) -> 2      different: max(up, left)
int cellValue(char a, char b, int diag, int up, int left) {
    // TODO: equal characters first, then the two "drop one" options
    // >>>
    if (a == b) return diag + 1;
    return max(up, left);
    // <<<
    // STUB: return -1;
}

int main() {
    EXPECT_EQ(cellValue('a', 'a', 0, 0, 0), 1);
    EXPECT_EQ(cellValue('c', 'c', 1, 2, 2), 2);
    EXPECT_EQ(cellValue('b', 'c', 1, 2, 1), 2);
    EXPECT_EQ(cellValue('b', 'c', 1, 1, 2), 2);
    EXPECT_EQ(cellValue('x', 'y', 0, 0, 0), 0);
    EXPECT_EQ(cellValue('e', 'e', 2, 2, 2), 3);
    EXPECT_EQ(cellValue('a', 'b', 5, 3, 4), 4);
    CHECK_REPORT();
}
