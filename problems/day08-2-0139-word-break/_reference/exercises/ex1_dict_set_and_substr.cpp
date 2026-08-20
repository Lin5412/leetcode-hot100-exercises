// Exercise 139-1  --  a hash set for the dictionary, and cutting a piece out of s
//
// The dictionary arrives as a vector<string>, which can only be searched by
// walking it. Every lookup in this problem asks the same question -- "is this
// exact piece a word?" -- so the vector gets copied once into an unordered_set
// and every later lookup is O(1) on average. This is the same reflex as problem
// 1's hash map: a container whose only job is membership testing.
//
// unordered_set is new here. It is unordered_map without the values: it stores
// keys, `insert` puts one in, `count` reports 0 or 1, and iterating it gives no
// useful order. Building one from a vector needs no loop at all, because every
// STL container has a constructor taking a pair of iterators.
//
// TIPS
//   unordered_set<string> dict(words.begin(), words.end());
//       copies every element of the vector into the set; duplicates collapse
//   dict.insert(w);                     the loop version, if you prefer it
//   dict.count(w)                       1 if present, 0 if not; returns size_t,
//                                       so compare as `dict.count(w) > 0`
//   dict.size()                         also size_t; cast with (int) before an
//                                       EXPECT_EQ against a plain int
//   s.substr(pos, len)                  a NEW string of len chars from index pos
//                                       -- second argument is a LENGTH, as on
//                                       problem 5
//   unordered_set<string> d = {"leet", "code"};      brace init, seen in main
//   `count` is also the name of a std algorithm, so never name a local variable
//   count; here it is only ever used as dict.count(...), which is unambiguous.

#include "check.h"

// Task 1: copy a word list into a set.
//   toSet({"leet", "code", "leet"}) has size 2
unordered_set<string> toSet(const vector<string>& words) {
    // TODO: one constructor call, no loop needed
    // >>>
    return unordered_set<string>(words.begin(), words.end());
    // <<<
    // STUB: return {};
}

// Task 2: is the piece of s that starts at `start` and is `len` characters long
// a dictionary word?
//   pieceInDict("leetcode", 0, 4, {"leet", "code"}) -> true    "leet"
//   pieceInDict("leetcode", 0, 5, {"leet", "code"}) -> false   "leetc"
bool pieceInDict(const string& s, int start, int len,
                 const unordered_set<string>& dict) {
    // TODO: cut the piece out, then ask the set
    // >>>
    return dict.count(s.substr(start, len)) > 0;
    // <<<
    // STUB: return false;
}

int main() {
    unordered_set<string> built = toSet(vector<string>({"leet", "code", "leet"}));
    EXPECT_EQ((int)built.size(), 2);
    EXPECT_EQ((int)built.count("leet"), 1);
    EXPECT_EQ((int)built.count("lee"), 0);
    EXPECT_EQ((int)toSet(vector<string>({})).size(), 0);

    unordered_set<string> dict = {"leet", "code"};
    EXPECT_TRUE(pieceInDict("leetcode", 0, 4, dict));
    EXPECT_TRUE(pieceInDict("leetcode", 4, 4, dict));
    EXPECT_FALSE(pieceInDict("leetcode", 0, 5, dict));
    EXPECT_FALSE(pieceInDict("leetcode", 0, 8, dict));
    EXPECT_FALSE(pieceInDict("leetcode", 3, 1, dict));
    CHECK_REPORT();
}
