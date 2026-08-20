// Exercise 11-2  --  the shape of a converging two-pointer loop
//
// One pointer starts at the front, one at the back, and they walk towards each
// other. Every iteration moves at least one of them, so the loop runs at most
// n - 1 times: that is where the O(n) comes from.
//
//   int l = 0, r = (int)v.size() - 1;
//   while (l < r) {
//       ...look at v[l] and v[r]...
//       ++l;   // or --r, or both -- the problem decides
//   }
//
// `l < r` (not `l <= r`) because the two ends must be different elements.
//
// TIPS
//   int r = (int)s.size() - 1;   cast BEFORE subtracting. s.size() is unsigned,
//                                so on an empty string s.size() - 1 is a huge
//                                positive number, not -1.
//   s[l], v[l]                   plain indexing works on string and vector.

#include "check.h"

// Task 1: is s the same read backwards? Use the two pointers, not a reversed
// copy.
//   isPalindrome("abba") -> true
//   isPalindrome("abca") -> false
//   isPalindrome("")     -> true
bool isPalindrome(const string& s) {
    // TODO: walk the ends inwards, bail out on the first mismatch
    // >>>
    int l = 0, r = (int)s.size() - 1;
    while (l < r) {
        if (s[l] != s[r]) return false;
        ++l;
        --r;
    }
    return true;
    // <<<
    // STUB: return false;
}

// Task 2: pair the first element with the last, the second with the
// second-to-last, ... and return their sums. A middle element left over when
// the length is odd is dropped.
//   pairSums({1, 2, 3, 4}) -> [5, 5]
//   pairSums({1, 2, 3})    -> [4]
//   pairSums({7})          -> []
vector<int> pairSums(const vector<int>& v) {
    // TODO: same loop, but move both pointers every time and record the sum
    // >>>
    vector<int> res;
    int l = 0, r = (int)v.size() - 1;
    while (l < r) {
        res.push_back(v[l] + v[r]);
        ++l;
        --r;
    }
    return res;
    // <<<
    // STUB: return {};
}

int main() {
    EXPECT_TRUE(isPalindrome("abba"));
    EXPECT_TRUE(isPalindrome("aba"));
    EXPECT_FALSE(isPalindrome("abca"));
    EXPECT_TRUE(isPalindrome("x"));
    EXPECT_TRUE(isPalindrome(""));
    EXPECT_EQ(pairSums(vector<int>({1, 2, 3, 4})), vector<int>({5, 5}));
    EXPECT_EQ(pairSums(vector<int>({1, 2, 3})), vector<int>({4}));
    EXPECT_EQ(pairSums(vector<int>({7})), vector<int>({}));
    EXPECT_EQ(pairSums(vector<int>({})), vector<int>({}));
    CHECK_REPORT();
}
