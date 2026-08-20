// 22. Generate Parentheses
// https://leetcode.com/problems/generate-parentheses/
//
// Fill in the method body, run `.\tools\run.ps1 22 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.

#include "check.h"

class Solution {
public:
    vector<string> generateParenthesis(int n) {
        // TODO: exercise 3's two branches, each guarded by exercise 2's condition
        return {};
    }
};

int main() {
    Solution s;
    EXPECT_SET_EQ(s.generateParenthesis(1), vector<string>({"()"}));
    EXPECT_SET_EQ(s.generateParenthesis(2), vector<string>({"(())", "()()"}));
    EXPECT_SET_EQ(s.generateParenthesis(3),
                  vector<string>({"((()))", "(()())", "(())()",
                                  "()(())", "()()()"}));
    EXPECT_EQ(s.generateParenthesis(4).size(), size_t(14));
    CHECK_REPORT();
}
