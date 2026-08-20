// Exercise 76-2  --  the answer, defined the slow and obvious way
//
// Before making it fast, write down what the answer IS: among all substrings of
// s that cover t, the shortest one; ties go to the leftmost; if none covers t,
// the empty string. Try every start and every length, keep the best. That is
// O(n^2) substrings times O(n) per check, far too slow for LeetCode's limit of
// 100000 characters -- but it is the definition, and it is the reference you
// can compare your fast version against on small inputs.
//
// `covers` is already written for you below, straight out of exercise 1.
//
// TIPS
//   s.substr(pos, len)          the substring starting at pos, len characters
//                               long; a shorter tail is fine, it just stops at
//                               the end of s. Second argument is a LENGTH, not
//                               an end index (you met this in problem 5).
//   int n = (int)s.size();
//   for (int i = 0; i < n; ++i)
//       for (int len = 1; i + len <= n; ++len) { ... }
//   Keep the best in two ordinary variables, e.g.
//       int bestLen = -1;  string best;
//   and replace them only when you find a STRICTLY shorter window, so that ties
//   keep the leftmost one.

#include "check.h"

bool covers(const string& window, const string& t) {
    vector<int> need(128, 0);
    for (char c : t) ++need[c];
    vector<int> have(128, 0);
    for (char c : window) ++have[c];
    for (int i = 0; i < 128; ++i) {
        if (have[i] < need[i]) return false;
    }
    return true;
}

// Task: the shortest substring of s that covers t, "" if there is none.
//   bruteMinWindow("ADOBECODEBANC", "ABC") -> "BANC"
//   bruteMinWindow("a", "aa")              -> ""
string bruteMinWindow(const string& s, const string& t) {
    // TODO: every start, every length, keep the shortest covering one
    // >>>
    int n = (int)s.size();
    int bestLen = -1;
    string best;
    for (int i = 0; i < n; ++i) {
        for (int len = 1; i + len <= n; ++len) {
            string window = s.substr(i, len);
            if (!covers(window, t)) continue;
            if (bestLen == -1 || len < bestLen) {
                bestLen = len;
                best = window;
            }
            break;
        }
    }
    return best;
    // <<<
    // STUB: return "";
}

int main() {
    EXPECT_EQ(bruteMinWindow("ADOBECODEBANC", "ABC"), string("BANC"));
    EXPECT_EQ(bruteMinWindow("a", "a"), string("a"));
    EXPECT_EQ(bruteMinWindow("a", "aa"), string(""));
    EXPECT_EQ(bruteMinWindow("aa", "aa"), string("aa"));
    EXPECT_EQ(bruteMinWindow("ab", "b"), string("b"));
    EXPECT_EQ(bruteMinWindow("bba", "ab"), string("ba"));
    EXPECT_EQ(bruteMinWindow("xyz", "w"), string(""));
    EXPECT_EQ(bruteMinWindow("cabwefgewcwaefgcf", "cae"), string("cwae"));
    CHECK_REPORT();
}
