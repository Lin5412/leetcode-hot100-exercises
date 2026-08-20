// 49. Group Anagrams
// https://leetcode.com/problems/group-anagrams/
//
// Fill in the method body, run `.\tools\run.ps1 49 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.

#include "check.h"

class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        // TODO: exercise 1 is the key of one string, exercise 2 is the bucketing
        return {};
    }
};

// Sorts inside each group so the checks below do not depend on any ordering.
static vector<vector<string>> normalized(vector<vector<string>> g) {
    for (auto& one : g) sort(one.begin(), one.end());
    return g;
}

int main() {
    Solution s;
    vector<string> a = {"eat", "tea", "tan", "ate", "nat", "bat"};
    vector<string> b = {""};
    vector<string> c = {"a"};
    vector<string> d = {"abc", "cba", "xyz"};
    EXPECT_SET_EQ(normalized(s.groupAnagrams(a)),
                  vector<vector<string>>({{"ate", "eat", "tea"},
                                          {"nat", "tan"},
                                          {"bat"}}));
    EXPECT_SET_EQ(normalized(s.groupAnagrams(b)), vector<vector<string>>({{""}}));
    EXPECT_SET_EQ(normalized(s.groupAnagrams(c)), vector<vector<string>>({{"a"}}));
    EXPECT_SET_EQ(normalized(s.groupAnagrams(d)),
                  vector<vector<string>>({{"abc", "cba"}, {"xyz"}}));
    CHECK_REPORT();
}
