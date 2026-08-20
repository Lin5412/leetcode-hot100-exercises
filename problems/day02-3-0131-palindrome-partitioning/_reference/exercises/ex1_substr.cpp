// Exercise 131-1  --  cutting pieces out of a string
//
// This problem hands back pieces of the input string, so the one call you must
// get right is substr.
//
//   s.substr(pos, len)
//
// The second argument is a LENGTH, not an end index. That is the mistake to
// inoculate yourself against: the piece from index lo to index hi INCLUSIVE is
//
//   s.substr(lo, hi - lo + 1)
//
// TIPS
//   string piece = s.substr(lo, hi - lo + 1);
//   s.substr(2)          everything from index 2 to the end
//   s.size()             length of the string, unsigned
//   s[i]                 the char at index i
//   substr never modifies s, it returns a fresh string.
//   Asking for more characters than are left is fine, you just get the rest.
//   Asking for pos > s.size() throws std::out_of_range; pos == s.size() is
//   legal and gives the empty string.
//   int n = (int)s.size();     use ints for lo / hi here so that hi - lo + 1
//                              never underflows into a huge unsigned number.

#include "check.h"

// Task 1: the substring from index lo to index hi, both included.
//   middle("abcde", 1, 3) -> "bcd"
//   middle("abcde", 2, 2) -> "c"
string middle(const string& s, int lo, int hi) {
    // TODO: one substr call, mind the length
    // >>>
    return s.substr(lo, hi - lo + 1);
    // <<<
    // STUB: return "";
}

// Task 2: every piece that starts at index start, shortest first.
//   pieces("abc", 0) -> ["a", "ab", "abc"]
//   pieces("abc", 1) -> ["b", "bc"]
//   pieces("abc", 3) -> []
vector<string> pieces(const string& s, int start) {
    // TODO: let the end index run from start to the last index
    // >>>
    vector<string> out;
    int n = (int)s.size();
    for (int end = start; end < n; ++end) {
        out.push_back(s.substr(start, end - start + 1));
    }
    return out;
    // <<<
    // STUB: return {};
}

int main() {
    EXPECT_EQ(middle("abcde", 1, 3), string("bcd"));
    EXPECT_EQ(middle("abcde", 0, 4), string("abcde"));
    EXPECT_EQ(middle("abcde", 2, 2), string("c"));
    EXPECT_EQ(middle("abcde", 4, 4), string("e"));
    EXPECT_EQ(pieces("abc", 0), vector<string>({"a", "ab", "abc"}));
    EXPECT_EQ(pieces("abc", 1), vector<string>({"b", "bc"}));
    EXPECT_EQ(pieces("abc", 2), vector<string>({"c"}));
    EXPECT_EQ(pieces("abc", 3), vector<string>({}));
    EXPECT_EQ(pieces("aab", 0), vector<string>({"a", "aa", "aab"}));
    CHECK_REPORT();
}
