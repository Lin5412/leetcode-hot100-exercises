// Exercise 76-3  --  keeping "how many kinds are satisfied" up to date in O(1)
//
// Exercise 1 answers "is this window covering?" by sweeping 128 slots. Doing that
// on every step of a sliding window would cost O(128 n), and worse, it throws
// away everything you knew a moment ago. A window only ever changes by one
// character at a time, so the answer should be repairable in O(1).
//
// Keep one integer, `formed`: the number of DISTINCT characters of t for which
// the window already holds enough copies. The window covers t exactly when
// `formed` equals the number of distinct characters in t.
//
// The two update rules are short and not symmetric-looking, which is the whole
// point of this exercise:
//
//     letting c IN:      ++have[c];
//                        if (have[c] == need[c]) ++formed;
//
//     kicking c OUT:     if (have[c] == need[c]) --formed;
//                        --have[c];
//
// Note where the test sits. Coming in, you test AFTER the increment: the count
// just reached the requirement, so one more kind is now satisfied. Going out,
// you test BEFORE the decrement: the count is exactly at the requirement and is
// about to fall below it, so a kind is about to be lost. Swap either order and
// `formed` drifts.
//
// Why `== need[c]` and not `>= need[c]`: equality fires exactly once per kind,
// on the crossing. A window holding three 'a' when t needs two must not count
// 'a' twice. And a character that is not in t has need[c] == 0 while have[c] is
// at least 1 whenever it is in the window, so it never fires -- no extra test
// for "is c even in t" is needed.
//
// TIPS
//   vector<int> need(128, 0);   for (char c : t) ++need[c];
//   vector<int> have(128, 0);
//   vector<int> out;            out.push_back(formed);
//   for (char c : s) { ... }    the same string is walked twice below

#include "check.h"

// Task: start from an empty window and a formed of 0.
//   Phase 1: let the characters of s in, one at a time, left to right,
//            recording `formed` after each one.
//   Phase 2: then kick them out again in the same order (that is, from the left
//            end of the window), recording `formed` after each one.
// Return the phase 1 record followed by the phase 2 record, so the result has
// length 2 * s.size().
//   formedTrace("ABC", "ADOBEC") -> [1,1,1,2,2,3, 2,2,2,1,1,0]
vector<int> formedTrace(const string& t, const string& s) {
    // TODO: the two update rules, in two loops over s
    // >>>
    vector<int> need(128, 0);
    for (char c : t) ++need[c];
    vector<int> have(128, 0);
    int formed = 0;
    vector<int> out;
    for (char c : s) {
        ++have[c];
        if (have[c] == need[c]) ++formed;
        out.push_back(formed);
    }
    for (char c : s) {
        if (have[c] == need[c]) --formed;
        --have[c];
        out.push_back(formed);
    }
    return out;
    // <<<
    // STUB: return {};
}

int main() {
    EXPECT_EQ(formedTrace("ABC", "ADOBEC"),
              vector<int>({1, 1, 1, 2, 2, 3, 2, 2, 2, 1, 1, 0}));
    EXPECT_EQ(formedTrace("a", "aa"), vector<int>({1, 1, 1, 0}));
    EXPECT_EQ(formedTrace("ab", "ba"), vector<int>({1, 2, 1, 0}));
    EXPECT_EQ(formedTrace("AA", "ABA"), vector<int>({0, 0, 1, 0, 0, 0}));
    EXPECT_EQ(formedTrace("ABC", "XYZ"), vector<int>({0, 0, 0, 0, 0, 0}));
    EXPECT_EQ(formedTrace("aab", "aabb"),
              vector<int>({0, 1, 2, 2, 1, 1, 1, 0}));
    CHECK_REPORT();
}
