// Exercise 5-2  --  grow a palindrome outwards from its centre
//
// Every palindrome has a centre. Start with a pair of indices sitting on that
// centre and push them apart while the characters still match:
//
//   while (left >= 0 && right < n && s[left] == s[right]) { --left; ++right; }
//
// When the loop stops, left and right have each moved one step too far, so the
// palindrome is s[left+1 .. right-1] and its length is right - left - 1.
//
// Two kinds of centre:
//   odd length,  centred on one char:   left = right = i
//   even length, centred between two:   left = i, right = i + 1
// A centre where the two characters already differ simply gives length 0.
//
// TIPS
//   int n = (int)s.size();
//   The three conditions in the while must be in that order: the bounds checks
//   come first, otherwise s[left] is read with left == -1.
//   No new STL call is needed here, only the loop.

#include "check.h"

// Task: the length of the longest palindrome centred at (left, right), obtained
// by pushing the two indices apart as long as the characters match.
//   expandLength("babad", 1, 1) -> 3   ("aba")
//   expandLength("babad", 0, 1) -> 0   ("b" and "a" differ, nothing to grow)
//   expandLength("cbbd", 1, 2)  -> 2   ("bb")
int expandLength(const string& s, int left, int right) {
    // TODO: push the two indices apart, then report the length
    // >>>
    int n = (int)s.size();
    while (left >= 0 && right < n && s[left] == s[right]) {
        --left;
        ++right;
    }
    return right - left - 1;
    // <<<
    // STUB: return 0;
}

int main() {
    EXPECT_EQ(expandLength("babad", 0, 0), 1);
    EXPECT_EQ(expandLength("babad", 1, 1), 3);
    EXPECT_EQ(expandLength("babad", 2, 2), 3);
    EXPECT_EQ(expandLength("babad", 4, 4), 1);
    EXPECT_EQ(expandLength("babad", 0, 1), 0);
    EXPECT_EQ(expandLength("cbbd", 1, 2), 2);
    EXPECT_EQ(expandLength("aaaa", 1, 2), 4);
    EXPECT_EQ(expandLength("aaaa", 0, 0), 1);
    EXPECT_EQ(expandLength("a", 0, 0), 1);
    CHECK_REPORT();
}
