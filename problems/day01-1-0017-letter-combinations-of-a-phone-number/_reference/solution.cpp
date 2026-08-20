// 17. Letter Combinations of a Phone Number
// https://leetcode.com/problems/letter-combinations-of-a-phone-number/
//
// Fill in the method body, run `.\tools\run.ps1 17 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.

#include "check.h"

class Solution {
public:
    vector<string> letterCombinations(string digits) {
        // TODO: exercise 2 gives you the letters of a digit, exercise 3 gives you the walk
        // >>>
        if (digits.empty()) return {};
        static const string letters[8] = {"abc", "def", "ghi", "jkl",
                                          "mno", "pqrs", "tuv", "wxyz"};
        vector<string> res;
        string cur;
        function<void(size_t)> dfs = [&](size_t depth) {
            if (depth == digits.size()) {
                res.push_back(cur);
                return;
            }
            for (char c : letters[digits[depth] - '2']) {
                cur.push_back(c);
                dfs(depth + 1);
                cur.pop_back();
            }
        };
        dfs(0);
        return res;
        // <<<
        // STUB: return {};
    }
};

int main() {
    Solution s;
    EXPECT_SET_EQ(s.letterCombinations("23"),
                  vector<string>({"ad", "ae", "af", "bd", "be", "bf",
                                  "cd", "ce", "cf"}));
    EXPECT_SET_EQ(s.letterCombinations("2"), vector<string>({"a", "b", "c"}));
    EXPECT_SET_EQ(s.letterCombinations("79"),
                  vector<string>({"pw", "px", "py", "pz", "qw", "qx", "qy", "qz",
                                  "rw", "rx", "ry", "rz", "sw", "sx", "sy", "sz"}));
    EXPECT_SET_EQ(s.letterCombinations(""), vector<string>({}));
    CHECK_REPORT();
}
