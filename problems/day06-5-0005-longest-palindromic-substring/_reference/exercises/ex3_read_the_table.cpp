// Exercise 5-3  --  what a DP state IS, and how the answer comes out of the table
//
// This is your first dynamic programming problem, so the three parts get one
// exercise each. This one is only about the FIRST part: the state.
//
// A state is a table entry plus a sentence saying what that entry means. Here:
//
//     isPal[i][j] == 1  means  "the substring s[i..j] is a palindrome"
//
// That sentence is the whole design decision. Everything later (the transition
// in exercise 4, the fill order in exercise 5) only exists to fill this table; and the
// answer to the problem has to be readable off the finished table. Note what the
// state is NOT: it is not "the answer for the prefix s[0..i]", and it does not
// store any string. It stores one yes/no fact per index pair.
//
// `bruteTable` below fills the table the slow honest way, one substring at a
// time, O(n^3) in total. Pretend it is a black box that hands you a correct
// table; your job is the last step, reading the answer out of it. Exercise 5 will
// replace the black box with the actual DP.
//
// Only entries with i <= j mean anything. The lower half is left at 0.
//
// TIPS
//   int n = (int)isPal.size();          number of rows
//   isPal[i][j]                         1 or 0
//   Scan every pair i <= j, keep the longest entry that is 1. The length of
//   s[i..j] is j - i + 1.
//   return make_pair(bestStart, bestLen);      builds a pair<int, int>
//   Ties: keep the FIRST one you meet with a strictly larger length, so scanning
//   i upwards gives the leftmost of the longest.

#include "check.h"

vector<vector<int>> bruteTable(const string& s) {
    int n = (int)s.size();
    vector<vector<int>> isPal(n, vector<int>(n, 0));
    for (int i = 0; i < n; ++i) {
        for (int j = i; j < n; ++j) {
            int left = i;
            int right = j;
            bool ok = true;
            while (left < right) {
                if (s[left] != s[right]) {
                    ok = false;
                    break;
                }
                ++left;
                --right;
            }
            isPal[i][j] = ok ? 1 : 0;
        }
    }
    return isPal;
}

// Task: given a finished table, return (start index, length) of the longest
// palindromic substring. On a tie return the leftmost one. An empty table means
// an empty string, so return (0, 0).
//   bruteTable("babad") -> (0, 3)     "bab"
//   bruteTable("cbbd")  -> (1, 2)     "bb"
pair<int, int> longestFromTable(const vector<vector<int>>& isPal) {
    // TODO: scan every i <= j, remember the longest entry that is 1
    // >>>
    int n = (int)isPal.size();
    int bestStart = 0;
    int bestLen = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = i; j < n; ++j) {
            if (isPal[i][j] == 1 && j - i + 1 > bestLen) {
                bestLen = j - i + 1;
                bestStart = i;
            }
        }
    }
    return make_pair(bestStart, bestLen);
    // <<<
    // STUB: return make_pair(0, 0);
}

int main() {
    EXPECT_EQ(longestFromTable(bruteTable("babad")), make_pair(0, 3));
    EXPECT_EQ(longestFromTable(bruteTable("cbbd")), make_pair(1, 2));
    EXPECT_EQ(longestFromTable(bruteTable("a")), make_pair(0, 1));
    EXPECT_EQ(longestFromTable(bruteTable("ac")), make_pair(0, 1));
    EXPECT_EQ(longestFromTable(bruteTable("aaaa")), make_pair(0, 4));
    EXPECT_EQ(longestFromTable(bruteTable("abacdfgdcaba")), make_pair(0, 3));
    EXPECT_EQ(longestFromTable(bruteTable("")), make_pair(0, 0));

    // The table really does describe every substring, not just the best one.
    vector<vector<int>> table = bruteTable("cbbd");
    EXPECT_EQ(table[1][2], 1);
    EXPECT_EQ(table[0][3], 0);
    EXPECT_EQ(table[3][3], 1);
    CHECK_REPORT();
}
