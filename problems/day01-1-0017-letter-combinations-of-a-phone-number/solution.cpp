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
        return {};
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
