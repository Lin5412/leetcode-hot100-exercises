// Exercise 139-2  --  the prefix state, and the loop over split points
//
// In #70 and #198 the state was indexed by a position in the input. Here it is indexed
// by a LENGTH:
//
//     ok[i] means "the first i characters of s can be cut into dictionary words"
//
// so ok has n+1 cells, ok[0] talks about the empty prefix, and ok[n] is the
// answer to the problem. Getting used to "cell i = prefix of length i" is worth
// more than this problem is: it is the standard state for anything that chops a
// sequence into pieces.
//
// The transition asks about the LAST piece. If the prefix of length i splits at
// all, then some split point j < i has the prefix of length j already splitting
// and s[j..i-1] being a single dictionary word:
//
//     ok[i] = OR over j = 0..i-1 of ( ok[j] AND s.substr(j, i - j) is a word )
//
// Unlike the robber's two candidates, there are up to i candidates here, so the
// transition contains a loop. The cells it reads all have index < i, so filling
// the table left to right is legal -- which is exercise 3's job. Here the earlier
// cells are simply handed to you, already correct.
//
// TIPS
//   for (int j = 0; j < i; ++j) { ... }
//   ok[j]                               a bool out of the vector<bool>
//   s.substr(j, i - j)                  the piece from j up to i-1: LENGTH i - j
//   dict.count(s.substr(j, i - j)) > 0
//   if (ok[j] && dict.count(s.substr(j, i - j)) > 0) return true;
//   return false;                       no split point worked
//   Returning as soon as one j works is both correct and faster; there is no
//   need to keep scanning.

#include "check.h"

// Task: decide ok[i] from the cells ok[0..i-1], which are already filled in.
// `ok` has exactly i entries here, one per index the loop is allowed to read.
//   s = "leetcode", dict = {"leet", "code"}
//   prefixBreakable(s, 4, {true, false, false, false}, dict) -> true   ("leet")
//   prefixBreakable(s, 3, {true, false, false}, dict)        -> false  ("lee")
bool prefixBreakable(const string& s, int i, const vector<bool>& ok,
                     const unordered_set<string>& dict) {
    // TODO: try every split point j, stop at the first that works
    // >>>
    for (int j = 0; j < i; ++j) {
        if (ok[j] && dict.count(s.substr(j, i - j)) > 0) return true;
    }
    return false;
    // <<<
    // STUB: return false;
}

int main() {
    unordered_set<string> dict = {"leet", "code"};
    string s = "leetcode";
    vector<bool> ok4 = {true, false, false, false};
    EXPECT_TRUE(prefixBreakable(s, 4, ok4, dict));

    vector<bool> ok3 = {true, false, false};
    EXPECT_FALSE(prefixBreakable(s, 3, ok3, dict));

    vector<bool> ok8 = {true, false, false, false, true, false, false, false};
    EXPECT_TRUE(prefixBreakable(s, 8, ok8, dict));

    // The empty prefix has no split point at all, so this rule must say false
    // for i = 0. ok[0] is a base case written down by hand, not computed.
    vector<bool> ok0 = {};
    EXPECT_FALSE(prefixBreakable(s, 0, ok0, dict));

    unordered_set<string> dict2 = {"cats", "dog", "sand", "and", "cat"};
    string t = "catsandog";
    vector<bool> t7 = {true, false, false, true, true, false, false};
    EXPECT_TRUE(prefixBreakable(t, 7, t7, dict2));

    vector<bool> t9 = {true, false, false, true, true, false, false, true, false};
    EXPECT_FALSE(prefixBreakable(t, 9, t9, dict2));

    // Only ok[j] cells that are true may be extended: the piece "code" is a word,
    // but the prefix "leetc" before it is not splittable, so this is false.
    unordered_set<string> dict3 = {"code"};
    vector<bool> bad = {true, false, false, false, false, false, false, false, false};
    EXPECT_FALSE(prefixBreakable("leetccode", 9, bad, dict3));
    CHECK_REPORT();
}
