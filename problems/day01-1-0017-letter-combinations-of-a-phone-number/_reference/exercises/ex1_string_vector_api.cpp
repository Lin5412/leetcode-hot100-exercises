// Exercise 17-1  --  string and vector<string> basics
//
// TIPS
//   vector<string> res;        an empty vector of strings
//   res.push_back(cur);        append a COPY of cur at the end
//   res.size(), res.empty()    size / emptiness
//   string cur;                an empty string
//   cur.push_back(c);          append one char at the end  (cur += c is the same)
//   cur.pop_back();            delete the last char
//   for (char c : s) { ... }   range-for: c is each char of s, in order
//
// push_back on a string, pop_back on a string, push_back on a vector, range-for:
// that is the entire physical machinery of backtracking. Nothing else is needed.

#include "check.h"

// Task 1: return every prefix of s, shortest first.
//   prefixes("abc") -> ["a", "ab", "abc"]
//   prefixes("")    -> []
vector<string> prefixes(const string& s) {
    // TODO: grow one char at a time and record each intermediate string
    // >>>
    vector<string> res;
    string cur;
    for (char c : s) {
        cur.push_back(c);
        res.push_back(cur);
    }
    return res;
    // <<<
    // STUB: return {};
}

// Task 2: delete the last k characters of s and return what is left.
// Deleting more characters than s has must leave an empty string, not crash.
//   dropLast("abcde", 2) -> "abc"
//   dropLast("ab", 5)    -> ""
string dropLast(string s, int k) {
    // TODO: pop_back k times, but never from an empty string
    // >>>
    for (int i = 0; i < k && !s.empty(); ++i) s.pop_back();
    return s;
    // <<<
    // STUB: return s;
}

int main() {
    EXPECT_EQ(prefixes("abc"), vector<string>({"a", "ab", "abc"}));
    EXPECT_EQ(prefixes("z"), vector<string>({"z"}));
    EXPECT_EQ(prefixes(""), vector<string>({}));
    EXPECT_EQ(dropLast("abcde", 2), string("abc"));
    EXPECT_EQ(dropLast("ab", 5), string(""));
    EXPECT_EQ(dropLast("ab", 0), string("ab"));
    CHECK_REPORT();
}
