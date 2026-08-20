// Exercise 394-3  --  decode the EASY grammar, the one without nesting
//
// Same encoding as #394, but with a promise: no k[...] block ever contains
// another one. "3[a]2[bc]xy" -> "aaabcbcxy". Under that promise you need no
// stack at all -- two variables are enough:
//
//     k     the number currently being read
//     body  the characters collected since the last '['
//
// and the four character classes drive everything:
//
//     digit  -> extend k                     (exercise 1)
//     '['    -> start a fresh empty body
//     ']'    -> append k copies of body to the output, reset k and body (exercise 2)
//     letter -> append to body if inside a bracket, else straight to the output
//
// Write it, then look at "3[a2[c]]" and see precisely what breaks: the inner '['
// arrives while k and body are already in use, and you have nowhere to put the
// outer pair. Something that remembers pending work in last-in-first-out order
// is needed -- a stack. That is the step from this exercise to the real problem.
//
// TIPS
//   isdigit(c)                     k = k * 10 + (c - '0');
//   bool inside = false;           are we between '[' and ']' right now
//   res += repeatString(body, k);  repeatString is given to you below
//   body.clear();                  empty a string without recreating it
//   k = 0;                         reset the count after using it

#include "check.h"

string repeatString(const string& s, int k) {
    string res;
    for (int i = 0; i < k; ++i) res += s;
    return res;
}

// Task: decode s, given that no bracket pair is nested inside another.
//   decodeFlat("3[a]2[bc]")     -> "aaabcbc"
//   decodeFlat("2[abc]3[cd]ef") -> "abcabccdcdcdef"
//   decodeFlat("xyz")           -> "xyz"
//   decodeFlat("10[a]")         -> "aaaaaaaaaa"
string decodeFlat(const string& s) {
    // TODO: one pass, four character classes, no stack
    // >>>
    string res;
    string body;
    int k = 0;
    bool inside = false;
    for (char c : s) {
        if (isdigit(c)) {
            k = k * 10 + (c - '0');
        } else if (c == '[') {
            inside = true;
            body.clear();
        } else if (c == ']') {
            res += repeatString(body, k);
            body.clear();
            k = 0;
            inside = false;
        } else if (inside) {
            body += c;
        } else {
            res += c;
        }
    }
    return res;
    // <<<
    // STUB: return s;
}

int main() {
    EXPECT_EQ(decodeFlat("3[a]2[bc]"), string("aaabcbc"));
    EXPECT_EQ(decodeFlat("2[abc]3[cd]ef"), string("abcabccdcdcdef"));
    EXPECT_EQ(decodeFlat("10[a]"), string("aaaaaaaaaa"));
    EXPECT_EQ(decodeFlat("ab3[c]"), string("abccc"));
    EXPECT_EQ(decodeFlat("1[z]"), string("z"));
    EXPECT_EQ(decodeFlat("xyz"), string("xyz"));
    CHECK_REPORT();
}
