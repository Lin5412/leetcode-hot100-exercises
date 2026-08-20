// Exercise 76-1  --  what does "this window covers t" actually mean?
//
// t may contain repeats, and they count: for t = "aab" a window must hold at
// least two 'a' and at least one 'b'. So "covering" is a statement about counts,
// not about presence.
//
// Build one count table for t (call it `need`) and one for the window (call it
// `have`), both with the 128-slot trick from exercise 3-1. Then t is covered when
//
//     have[c] >= need[c]   for every character c
//
// This exercise asks for the more useful number: how many DIFFERENT characters are
// still short. Zero means covered. That count is exactly the quantity problem
// 76 has to keep up to date, so get comfortable with it now.
//
// TIPS
//   vector<int> need(128, 0);          128 counters starting at 0
//   for (char c : t) ++need[c];        a char used as an index is its ASCII code
//   for (int i = 0; i < 128; ++i) { ... }        sweep both tables together
//   Careful: a character the window has too MANY of is not short. Only
//   have[i] < need[i] counts, and only for slots where need[i] is above 0 --
//   which happens automatically, since have[i] < 0 is impossible.

#include "check.h"

// Task: how many distinct characters of t does `window` hold fewer copies of
// than t itself?  0 means window covers t.
//   missingKinds("", "ABC")        -> 3
//   missingKinds("ADOBEC", "ABC")  -> 0
//   missingKinds("AB", "ABC")      -> 1     (C is missing)
//   missingKinds("a", "aa")        -> 1     (one 'a' short still counts as one kind)
int missingKinds(const string& window, const string& t) {
    // TODO: build both tables, then compare them slot by slot
    // >>>
    vector<int> need(128, 0);
    for (char c : t) ++need[c];
    vector<int> have(128, 0);
    for (char c : window) ++have[c];
    int shortKinds = 0;
    for (int i = 0; i < 128; ++i) {
        if (have[i] < need[i]) ++shortKinds;
    }
    return shortKinds;
    // <<<
    // STUB: return -1;
}

int main() {
    EXPECT_EQ(missingKinds("", "ABC"), 3);
    EXPECT_EQ(missingKinds("ADOBEC", "ABC"), 0);
    EXPECT_EQ(missingKinds("AB", "ABC"), 1);
    EXPECT_EQ(missingKinds("ADOBE", "ABC"), 1);
    EXPECT_EQ(missingKinds("BANC", "ABC"), 0);
    EXPECT_EQ(missingKinds("a", "aa"), 1);
    EXPECT_EQ(missingKinds("aa", "aa"), 0);
    EXPECT_EQ(missingKinds("aaa", "aa"), 0);
    EXPECT_EQ(missingKinds("ab", "aab"), 1);
    EXPECT_EQ(missingKinds("xyz", "aab"), 2);
    EXPECT_EQ(missingKinds("ADOBEC", ""), 0);
    CHECK_REPORT();
}
