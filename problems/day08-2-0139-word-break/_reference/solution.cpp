// 139. Word Break
// https://leetcode.com/problems/word-break/
//
// Fill in the method body, run `.\tools\run.ps1 139 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.
//
// Exercise 3's table with exercise 2's cell rule inside it, and exercise 1's set built
// once at the top. The answer is ok[n], the cell for the whole string, not the
// last thing the loop happened to touch.

#include "check.h"

class Solution {
public:
    bool wordBreak(string s, vector<string>& wordDict) {
        // TODO: prefix table of n+1 bools, ok[0] = true, then i ascending
        // >>>
        unordered_set<string> dict(wordDict.begin(), wordDict.end());
        int n = (int)s.size();
        vector<bool> ok(n + 1, false);
        ok[0] = true;
        for (int i = 1; i <= n; ++i) {
            for (int j = 0; j < i; ++j) {
                if (ok[j] && dict.count(s.substr(j, i - j)) > 0) {
                    ok[i] = true;
                    break;
                }
            }
        }
        return ok[n];
        // <<<
        // STUB: return false;
    }
};

int main() {
    Solution s;

    vector<string> d1 = {"leet", "code"};
    EXPECT_TRUE(s.wordBreak("leetcode", d1));

    vector<string> d2 = {"apple", "pen"};
    EXPECT_TRUE(s.wordBreak("applepenapple", d2));

    vector<string> d3 = {"cats", "dog", "sand", "and", "cat"};
    EXPECT_FALSE(s.wordBreak("catsandog", d3));

    vector<string> d4 = {"a"};
    EXPECT_TRUE(s.wordBreak("aaaaaaa", d4));

    vector<string> d5 = {"b"};
    EXPECT_FALSE(s.wordBreak("a", d5));

    vector<string> d6 = {"aaaa", "aaa"};
    EXPECT_TRUE(s.wordBreak("aaaaaaa", d6));
    EXPECT_FALSE(s.wordBreak("aaaaa", d6));

    // The greedy "take the longest word that fits" would eat "car" here and then
    // fail on the leftover "s". The table tries every split point instead.
    vector<string> d7 = {"car", "ca", "rs"};
    EXPECT_TRUE(s.wordBreak("cars", d7));
    CHECK_REPORT();
}
