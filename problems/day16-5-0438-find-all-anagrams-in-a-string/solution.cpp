// 438. Find All Anagrams in a String
// https://leetcode.com/problems/find-all-anagrams-in-a-string/
//
// Fill in the method body, run `.\tools\run.ps1 438 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.

#include "check.h"

class Solution {
public:
    vector<int> findAnagrams(string s, string p) {
        // TODO: exercise 1's histogram, slid over s with exercise 2's fixed window
        return {};
    }
};

int main() {
    Solution s;
    EXPECT_EQ(s.findAnagrams("cbaebabacd", "abc"), vector<int>({0, 6}));
    EXPECT_EQ(s.findAnagrams("abab", "ab"), vector<int>({0, 1, 2}));
    EXPECT_EQ(s.findAnagrams("a", "ab"), vector<int>({}));
    EXPECT_EQ(s.findAnagrams("aaaaa", "aa"), vector<int>({0, 1, 2, 3}));
    EXPECT_EQ(s.findAnagrams("abc", "d"), vector<int>({}));
    EXPECT_EQ(s.findAnagrams("baa", "aa"), vector<int>({1}));
    CHECK_REPORT();
}
