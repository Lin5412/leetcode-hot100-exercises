// 32. Longest Valid Parentheses
// https://leetcode.com/problems/longest-valid-parentheses/
//
// Fill in the method body, run `.\tools\run.ps1 32 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.
//
// Recommended assembly: exercise 2 marks every character that belongs to a matched
// pair, exercise 3 measures the longest block of consecutive marks. Two independent
// passes, O(n) time and O(n) space, and each half is something you already got
// green.
//
// If you would rather write the table version, exercise 5's rule inside a loop over
// i with `best = max(best, dp[i])` is also accepted, and the notes compare the
// two afterwards. Do not submit a solution that tests every substring: n is
// 30000 here.

#include "check.h"

class Solution {
public:
    int longestValidParentheses(string s) {
        // TODO: mark the matched positions, then measure the longest run
        // >>>
        int n = (int)s.size();
        vector<int> flag(n, 0);
        stack<int> openIdx;
        for (int i = 0; i < n; ++i) {
            if (s[i] == '(') {
                openIdx.push(i);
            } else if (!openIdx.empty()) {
                flag[openIdx.top()] = 1;
                openIdx.pop();
                flag[i] = 1;
            }
        }
        int best = 0;
        int run = 0;
        for (int i = 0; i < n; ++i) {
            if (flag[i] == 1) {
                ++run;
                if (run > best) best = run;
            } else {
                run = 0;
            }
        }
        return best;
        // <<<
        // STUB: return -1;
    }
};

int main() {
    Solution s;

    EXPECT_EQ(s.longestValidParentheses("(()"), 2);
    EXPECT_EQ(s.longestValidParentheses(")()())"), 4);
    EXPECT_EQ(s.longestValidParentheses("()(())"), 6);
    EXPECT_EQ(s.longestValidParentheses("(()())"), 6);
    EXPECT_EQ(s.longestValidParentheses("()(()"), 2);
    EXPECT_EQ(s.longestValidParentheses("))(("), 0);
    EXPECT_EQ(s.longestValidParentheses("()(())(("), 6);
    EXPECT_EQ(s.longestValidParentheses("(((("), 0);
    EXPECT_EQ(s.longestValidParentheses(""), 0);
    EXPECT_EQ(s.longestValidParentheses(string(15000, '(') + string(15000, ')')),
              30000);
    CHECK_REPORT();
}
