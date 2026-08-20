// Exercise 394-2  --  repeating a string k times
//
// C++ has no `s * k` for strings (Python does; that habit costs people a
// compile error here). Build it with a loop and +=.
//
// TIPS
//   string res;                    an empty string
//   res += s;                      append the whole string s
//   res += c;                      append one char (same as res.push_back(c))
//   string(k, c)                   k copies of the single CHARACTER c, e.g.
//                                  string(3, 'a') is "aaa". Only for one char.
//   for (int i = 0; i < k; ++i)    the general case
//   k == 0 must give the empty string, and the loop already does that.

#include "check.h"

// Task 1: k copies of s, concatenated.
//   repeatString("ab", 3) -> "ababab"
//   repeatString("ab", 0) -> ""
//   repeatString("", 5)   -> ""
string repeatString(const string& s, int k) {
    // TODO: append s to a result string k times
    // >>>
    string res;
    for (int i = 0; i < k; ++i) res += s;
    return res;
    // <<<
    // STUB: return s;
}

// Task 2: prefix, then k copies of part. This is exactly the shape #394 needs
// when a ']' closes: the text from before the bracket, then the repeated body.
//   appendRepeated("xy", "ab", 2) -> "xyabab"
//   appendRepeated("xy", "ab", 0) -> "xy"
string appendRepeated(const string& prefix, const string& part, int k) {
    // TODO: reuse task 1
    // >>>
    return prefix + repeatString(part, k);
    // <<<
    // STUB: return part;
}

int main() {
    EXPECT_EQ(repeatString("ab", 3), string("ababab"));
    EXPECT_EQ(repeatString("a", 4), string("aaaa"));
    EXPECT_EQ(repeatString("ab", 1), string("ab"));
    EXPECT_EQ(repeatString("ab", 0), string(""));
    EXPECT_EQ(repeatString("", 5), string(""));
    EXPECT_EQ(appendRepeated("xy", "ab", 2), string("xyabab"));
    EXPECT_EQ(appendRepeated("xy", "ab", 0), string("xy"));
    EXPECT_EQ(appendRepeated("", "c", 3), string("ccc"));
    CHECK_REPORT();
}
