// Exercise 3-1  --  counting characters with a plain array
//
// "How many times does each character occur" is a hash map question, and
// unordered_map<char,int> would work. But when the keys are characters there is
// something cheaper and much easier to read: a vector of 128 ints, one slot per
// ASCII code, used directly as the table.
//
//     vector<int> freq(128, 0);     // 128 counters, all starting at 0
//     ++freq[c];                    // c is a char; used as an index it IS its
//                                   // ASCII code ('A' is 65, 'a' is 97)
//     freq[c]                       // how many c's have been counted so far
//
// This is the same "character to index" idiom as problem 17's
// `letters[digit - '2']`, minus the offset. It costs 128 ints no matter how
// long the string is, and every operation is O(1) with no hashing.
//
// TIPS
//   vector<int> freq(128, 0);          the two-argument constructor: 128 copies of 0
//   for (char c : s) { ++freq[c]; }    range-for over a string gives you chars
//   for (int i = 0; i < 128; ++i)      sweep the table afterwards
//   s.size(), s.empty()                length / emptiness of a string
//
// Constraint note: this problem's strings hold letters, digits, symbols and
// spaces, all of which are ASCII codes below 128, so 128 slots are enough.

#include "check.h"

// Task 1: how many DIFFERENT characters appear in s?
//   distinctChars("abcabcbb") -> 3        distinctChars("") -> 0
int distinctChars(const string& s) {
    // TODO: count, then sweep the table and count the non-zero slots
    // >>>
    vector<int> freq(128, 0);
    for (char c : s) ++freq[c];
    int kinds = 0;
    for (int i = 0; i < 128; ++i) {
        if (freq[i] > 0) ++kinds;
    }
    return kinds;
    // <<<
    // STUB: return -1;
}

// Task 2: does some character occur more than once in s?
//   hasDuplicate("abc") -> false          hasDuplicate("abca") -> true
bool hasDuplicate(const string& s) {
    // TODO: count, then look for a slot above 1
    // >>>
    vector<int> freq(128, 0);
    for (char c : s) ++freq[c];
    for (int i = 0; i < 128; ++i) {
        if (freq[i] > 1) return true;
    }
    return false;
    // <<<
    // STUB: return true;
}

int main() {
    EXPECT_EQ(distinctChars("abcabcbb"), 3);
    EXPECT_EQ(distinctChars("bbbbb"), 1);
    EXPECT_EQ(distinctChars("pwwkew"), 4);
    EXPECT_EQ(distinctChars(""), 0);
    EXPECT_EQ(distinctChars("a b a"), 3);

    EXPECT_FALSE(hasDuplicate("abc"));
    EXPECT_TRUE(hasDuplicate("abca"));
    EXPECT_TRUE(hasDuplicate("bb"));
    EXPECT_FALSE(hasDuplicate(""));
    EXPECT_FALSE(hasDuplicate("pwke"));
    EXPECT_TRUE(hasDuplicate("pwwkew"));
    CHECK_REPORT();
}
