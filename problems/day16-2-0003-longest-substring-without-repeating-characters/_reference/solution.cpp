// 3. Longest Substring Without Repeating Characters
// https://leetcode.com/problems/longest-substring-without-repeating-characters/
//
// Fill in the method body, run `.\tools\run.ps1 3 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.
//
// Exercise 2's template, with exercise 1's frequency table as the window summary.
// The window is invalid exactly when the character that just came in now has a
// count above 1 -- no other character can have become a duplicate, since the
// window was clean a moment ago. So the repair loop only has to watch that one
// counter.

#include "check.h"

class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        // TODO: expand right, shrink from the left until s[right] is unique again
        // >>>
        vector<int> freq(128, 0);
        int left = 0;
        int best = 0;
        for (int right = 0; right < (int)s.size(); ++right) {
            ++freq[s[right]];
            while (freq[s[right]] > 1) {
                --freq[s[left]];
                ++left;
            }
            best = max(best, right - left + 1);
        }
        return best;
        // <<<
        // STUB: return -1;
    }
};

int main() {
    Solution s;
    EXPECT_EQ(s.lengthOfLongestSubstring("abcabcbb"), 3);
    EXPECT_EQ(s.lengthOfLongestSubstring("bbbbb"), 1);
    EXPECT_EQ(s.lengthOfLongestSubstring("pwwkew"), 3);
    EXPECT_EQ(s.lengthOfLongestSubstring(""), 0);
    EXPECT_EQ(s.lengthOfLongestSubstring(" "), 1);
    EXPECT_EQ(s.lengthOfLongestSubstring("au"), 2);
    EXPECT_EQ(s.lengthOfLongestSubstring("dvdf"), 3);
    EXPECT_EQ(s.lengthOfLongestSubstring("abba"), 2);
    EXPECT_EQ(s.lengthOfLongestSubstring("tmmzuxt"), 5);
    CHECK_REPORT();
}
