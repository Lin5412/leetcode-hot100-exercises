// 20. Valid Parentheses
// https://leetcode.com/problems/valid-parentheses/
//
// Fill in the method body, run `.\tools\run.ps1 20 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.

#include "check.h"

class Solution {
public:
    bool isValid(string s) {
        // TODO: exercise 2's two failure modes, but with exercise 1's stack<char>
        return true;
    }
};

int main() {
    Solution s;
    EXPECT_FALSE(s.isValid("(]"));
    EXPECT_FALSE(s.isValid("([)]"));
    EXPECT_FALSE(s.isValid("("));
    EXPECT_FALSE(s.isValid("]"));
    EXPECT_FALSE(s.isValid("(){}}{"));
    EXPECT_TRUE(s.isValid("()"));
    EXPECT_TRUE(s.isValid("()[]{}"));
    EXPECT_TRUE(s.isValid("([])"));
    EXPECT_TRUE(s.isValid("{[()]}"));
    CHECK_REPORT();
}
