// Exercise 438-1  --  counting letters, and comparing two counts
//
// "Is a an anagram of b" means "a and b have the same letter counts". With only
// 26 lowercase letters the count table is a plain vector<int> of length 26, and
// c - 'a' turns a letter into its slot (same trick as digits[i] - '2' on day 1).
//
// TIPS
//   vector<int> cnt(26, 0);        26 slots, all zero
//   cnt[c - 'a'] += 1;             count one occurrence of letter c
//   for (char c : s) { ... }       range-for over a string
//   x == y                         on two vector<int>: true when they are the
//                                  same length and equal element by element.
//                                  You do NOT have to write the 26 comparisons.
//   s.size()                       returns size_t, not int. Compare it against
//                                  another .size(), or cast: (int)s.size()

#include "check.h"

// Task 1: the letter histogram of s.
//   countLetters("abca") -> a vector of 26 ints with 2 at slot 0, 1 at slot 1,
//                           1 at slot 2, 0 everywhere else
//   countLetters("")     -> 26 zeros
vector<int> countLetters(const string& s) {
    // TODO: one slot per letter, one pass over s
    // >>>
    vector<int> cnt(26, 0);
    for (char c : s) cnt[c - 'a'] += 1;
    return cnt;
    // <<<
    // STUB: return {};
}

// Task 2: is a a rearrangement of b?
//   isAnagram("cba", "abc") -> true
//   isAnagram("aab", "abb") -> false
//   isAnagram("ab", "abc")  -> false
bool isAnagram(const string& a, const string& b) {
    // TODO: two histograms, one comparison
    // >>>
    return countLetters(a) == countLetters(b);
    // <<<
    // STUB: return true;
}

int main() {
    vector<int> want(26, 0);
    want[0] = 2;
    want[1] = 1;
    want[2] = 1;
    EXPECT_EQ(countLetters("abca"), want);
    EXPECT_EQ(countLetters(""), vector<int>(26, 0));

    EXPECT_FALSE(isAnagram("aab", "abb"));
    EXPECT_FALSE(isAnagram("ab", "abc"));
    EXPECT_TRUE(isAnagram("cba", "abc"));
    EXPECT_TRUE(isAnagram("", ""));
    EXPECT_TRUE(isAnagram("zz", "zz"));
    CHECK_REPORT();
}
