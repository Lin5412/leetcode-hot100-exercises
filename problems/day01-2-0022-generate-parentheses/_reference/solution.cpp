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
        // >>>
        vector<string> res;
        string cur;
        function<void(int, int)> dfs = [&](int open, int close) {
            if ((int)cur.size() == 2 * n) {
                res.push_back(cur);
                return;
            }
            if (open < n) {
                cur.push_back('(');
                dfs(open + 1, close);
                cur.pop_back();
            }
            if (close < open) {
                cur.push_back(')');
                dfs(open, close + 1);
                cur.pop_back();
            }
        };
        dfs(0, 0);
        return res;
        // <<<
        // STUB: return {};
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
