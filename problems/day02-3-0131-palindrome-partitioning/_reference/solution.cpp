// 131. Palindrome Partitioning
// https://leetcode.com/problems/palindrome-partitioning/
//
// Fill in the method body, run `.\tools\run.ps1 131 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode. The
// private isPal goes with it.

#include "check.h"

class Solution {
public:
    vector<vector<string>> partition(string s) {
        // TODO: exercise 3's walk, with exercise 2's test deciding which pieces are allowed
        // >>>
        vector<vector<string>> res;
        vector<string> cur;
        int n = (int)s.size();
        function<void(int)> dfs = [&](int start) {
            if (start == n) {
                res.push_back(cur);
                return;
            }
            for (int end = start; end < n; ++end) {
                if (!isPal(s, start, end)) continue;
                cur.push_back(s.substr(start, end - start + 1));
                dfs(end + 1);
                cur.pop_back();
            }
        };
        dfs(0);
        return res;
        // <<<
        // STUB: return {};
    }

private:
    bool isPal(const string& s, int lo, int hi) {
        while (lo < hi) {
            if (s[lo] != s[hi]) return false;
            ++lo;
            --hi;
        }
        return true;
    }
};

int main() {
    Solution s;
    EXPECT_EQ(s.partition("aab"),
              vector<vector<string>>({{"a", "a", "b"}, {"aa", "b"}}));
    EXPECT_EQ(s.partition("a"), vector<vector<string>>({{"a"}}));
    EXPECT_EQ(s.partition("ab"), vector<vector<string>>({{"a", "b"}}));
    EXPECT_EQ(s.partition("aba"),
              vector<vector<string>>({{"a", "b", "a"}, {"aba"}}));
    EXPECT_EQ(s.partition("aaa"),
              vector<vector<string>>({{"a", "a", "a"},
                                      {"a", "aa"},
                                      {"aa", "a"},
                                      {"aaa"}}));
    EXPECT_EQ(s.partition("efe").size(), size_t(2));
    CHECK_REPORT();
}
