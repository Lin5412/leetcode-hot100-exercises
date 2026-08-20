// Exercise 49-1  --  a canonical form: sort the letters of a string
//
// Two strings are anagrams exactly when their sorted letters are identical.
// "sorted letters" is therefore a canonical form -- one representative that all
// members of a family share, and that nothing outside the family shares.
//
// TIPS
//   string t = s;                      a real copy; sorting t leaves s untouched
//   sort(t.begin(), t.end());          <algorithm>'s sort, ascending, in place,
//                                      returns nothing -- t itself is changed
//   a string behaves like a container of char: begin() / end() / size() / [] all work
//   a == b                             strings compare by content, not by address
//
// sort() takes an iterator PAIR, always begin() and end() of the same container.
// It sorts in place and returns void, so `t = sort(t.begin(), t.end());` does not
// compile -- a mistake worth making once here rather than inside the real problem.

#include "check.h"

// Task 1: return the letters of s in ascending order.
//   sortedKey("eat") -> "aet"
//   sortedKey("")    -> ""
string sortedKey(const string& s) {
    // TODO: copy, sort the copy, return it
    // >>>
    string t = s;
    sort(t.begin(), t.end());
    return t;
    // <<<
    // STUB: return "?";
}

// Task 2: are a and b anagrams of each other?
//   isAnagram("tan", "nat") -> true
//   isAnagram("ab", "abb")  -> false
bool isAnagram(const string& a, const string& b) {
    // TODO: one line, using task 1
    // >>>
    return sortedKey(a) == sortedKey(b);
    // <<<
    // STUB: return false;
}

int main() {
    EXPECT_EQ(sortedKey("eat"), string("aet"));
    EXPECT_EQ(sortedKey("tan"), string("ant"));
    EXPECT_EQ(sortedKey("bat"), string("abt"));
    EXPECT_EQ(sortedKey(""), string(""));
    EXPECT_TRUE(isAnagram("tan", "nat"));
    EXPECT_TRUE(isAnagram("", ""));
    EXPECT_FALSE(isAnagram("ab", "abb"));
    EXPECT_FALSE(isAnagram("bat", "cat"));
    CHECK_REPORT();
}
