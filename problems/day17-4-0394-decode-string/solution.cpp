// 394. Decode String
// https://leetcode.com/problems/decode-string/
//
// Fill in the method body, run `.\tools\run.ps1 394 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.

#include "check.h"

class Solution {
public:
    string decodeString(string s) {
        // TODO: exercise 3, but on '[' push the pending count and text onto two
        // stacks, and on ']' pop them back
        return s;
    }
};

int main() {
    Solution s;
    EXPECT_EQ(s.decodeString("3[a]2[bc]"), string("aaabcbc"));
    EXPECT_EQ(s.decodeString("3[a2[c]]"), string("accaccacc"));
    EXPECT_EQ(s.decodeString("2[abc]3[cd]ef"), string("abcabccdcdcdef"));
    EXPECT_EQ(s.decodeString("abc3[cd]xyz"), string("abccdcdcdxyz"));
    EXPECT_EQ(s.decodeString("2[a3[b]c]"), string("abbbcabbbc"));
    EXPECT_EQ(s.decodeString("10[a]"), string("aaaaaaaaaa"));
    EXPECT_EQ(s.decodeString("z"), string("z"));
    CHECK_REPORT();
}
