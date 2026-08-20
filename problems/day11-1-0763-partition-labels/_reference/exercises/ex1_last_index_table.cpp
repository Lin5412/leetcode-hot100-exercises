// Exercise 763-1  --  a 26-slot table: where does each letter appear last
//
// The input is lowercase letters only, so the natural "map" here is a plain
// vector of 26 ints indexed by `c - 'a'` ('a' -> 0, 'b' -> 1, ... 'z' -> 25).
// An unordered_map<char,int> would work too, but for a fixed tiny key set the
// array is smaller, faster and impossible to get wrong.
//
// TIPS
//   vector<int> pos(26, -1);           26 elements, every one initialised to -1
//   pos[s[i] - 'a'] = i;               store; a later write simply overwrites the
//                                      earlier one, which is why a single left to
//                                      right pass leaves the LAST index behind
//   for (int i = 0; i < (int)s.size(); ++i) { ... }
//                                      you need the index i here, so index-for,
//                                      not range-for
//   s[i]                               the i-th char of a string
//
// Subtracting two chars gives their distance as an int: 'c' - 'a' == 2.

#include "check.h"

// Task: return a vector of exactly 26 ints, where slot k holds the last index at
// which the k-th letter of the alphabet occurs in s, or -1 if it never occurs.
//   lastIndexTable("abac")  slot 0 ('a') -> 2, slot 1 ('b') -> 1,
//                           slot 2 ('c') -> 3, every other slot -> -1
vector<int> lastIndexTable(const string& s) {
    // TODO: build the table in one left-to-right pass
    // >>>
    vector<int> pos(26, -1);
    for (int i = 0; i < (int)s.size(); ++i) {
        pos[s[i] - 'a'] = i;
    }
    return pos;
    // <<<
    // STUB: return {};
}

int main() {
    vector<int> want1(26, -1);
    want1[0] = 2;
    want1[1] = 1;
    want1[2] = 3;
    EXPECT_EQ(lastIndexTable("abac"), want1);

    vector<int> want2(26, -1);
    want2[25] = 1;
    EXPECT_EQ(lastIndexTable("zz"), want2);

    vector<int> want3(26, -1);
    EXPECT_EQ(lastIndexTable(""), want3);

    vector<int> want4(26, -1);
    want4[4] = 8;
    want4[2] = 9;
    want4[1] = 6;
    want4[3] = 7;
    EXPECT_EQ(lastIndexTable("eccbbbbdec"), want4);
    CHECK_REPORT();
}
