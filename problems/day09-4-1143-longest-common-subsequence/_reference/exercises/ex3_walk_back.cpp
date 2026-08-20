// Exercise 1143-3  --  the table holds more than the answer: walk it backwards
//
// The problem only asks for a length, and that length is one cell: dp[n][m].
// But the finished table also knows WHICH characters make up that subsequence,
// and reading them out is the standard way to prove to yourself that you really
// understand what a cell means. This exercise does exactly that, on tables that are
// handed to you already filled (exercise 2's rule built them).
//
// Walk from the bottom-right corner backwards to (0, 0):
//
//     at (i, j) with i > 0 and j > 0:
//         a[i-1] == b[j-1]  ->  this character is part of the LCS: record it,
//                               then move diagonally to (i-1, j-1)
//         otherwise         ->  the cell took its value from the better of the
//                               two neighbours, so step to that neighbour:
//                               dp[i-1][j] >= dp[i][j-1] ? go up : go left
//     stop as soon as i == 0 or j == 0.
//
// Characters come out back to front, so reverse the string at the end.
//
// TIPS
//   int i = (int)a.size();
//   int j = (int)b.size();
//   string out;
//   out.push_back(a[i - 1]);
//   reverse(out.begin(), out.end());       in-place, returns nothing
//   return out;
//   dp[i][j] is the LCS length of a's first i chars and b's first j chars, so
//   the corner you start from is dp[a.size()][b.size()].
//   When the two neighbours tie, either direction gives a valid answer; the
//   tests below use `>=`, i.e. prefer going up.

#include "check.h"

// Task: given both strings and their finished dp table, return one longest
// common subsequence as a string.
//   a = "abcde", b = "ace"  ->  "ace"
//   a = "abc",   b = "def"  ->  ""
string lcsFromTable(const string& a, const string& b,
                    const vector<vector<int>>& dp) {
    // TODO: walk from (a.size(), b.size()) back to the border
    // >>>
    int i = (int)a.size();
    int j = (int)b.size();
    string out;
    while (i > 0 && j > 0) {
        if (a[i - 1] == b[j - 1]) {
            out.push_back(a[i - 1]);
            --i;
            --j;
        } else if (dp[i - 1][j] >= dp[i][j - 1]) {
            --i;
        } else {
            --j;
        }
    }
    reverse(out.begin(), out.end());
    return out;
    // <<<
    // STUB: return "";
}

int main() {
    vector<vector<int>> t1 = {{0, 0, 0, 0}, {0, 1, 1, 1}, {0, 1, 1, 1},
                              {0, 1, 2, 2}, {0, 1, 2, 2}, {0, 1, 2, 3}};
    EXPECT_EQ(lcsFromTable("abcde", "ace", t1), string("ace"));

    vector<vector<int>> t2 = {{0, 0, 0, 0}, {0, 0, 0, 0},
                              {0, 0, 0, 0}, {0, 0, 0, 0}};
    EXPECT_EQ(lcsFromTable("abc", "def", t2), string(""));

    vector<vector<int>> t3 = {{0, 0, 0, 0}, {0, 1, 1, 1},
                              {0, 1, 1, 1}, {0, 1, 1, 2}};
    EXPECT_EQ(lcsFromTable("aab", "azb", t3), string("ab"));

    vector<vector<int>> t4 = {{0, 0, 0, 0}, {0, 0, 1, 1}, {0, 0, 1, 1}};
    EXPECT_EQ(lcsFromTable("bl", "yby", t4), string("b"));

    // The corner cell is the answer to the original problem; the walk must
    // produce a string of exactly that length.
    EXPECT_EQ((int)lcsFromTable("abcde", "ace", t1).size(), t1[5][3]);
    CHECK_REPORT();
}
