// 763. Partition Labels
// https://leetcode.com/problems/partition-labels/
//
// Fill in the method body, run `.\tools\run.ps1 763 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.

#include "check.h"

class Solution {
public:
    vector<int> partitionLabels(string s) {
        // TODO: exercise 1 builds the table, exercise 2 does the walk. The reach of
        // position i is the last index of the letter sitting at position i.
        // >>>
        vector<int> lastPos(26, -1);
        for (int i = 0; i < (int)s.size(); ++i) {
            lastPos[s[i] - 'a'] = i;
        }
        vector<int> out;
        int segStart = 0;
        int segEnd = 0;
        for (int i = 0; i < (int)s.size(); ++i) {
            segEnd = max(segEnd, lastPos[s[i] - 'a']);
            if (i == segEnd) {
                out.push_back(i - segStart + 1);
                segStart = i + 1;
            }
        }
        return out;
        // <<<
        // STUB: return {};
    }
};

int main() {
    Solution s;
    EXPECT_EQ(s.partitionLabels("ababcbacadefegdehijhklij"), vector<int>({9, 7, 8}));
    EXPECT_EQ(s.partitionLabels("eccbbbbdec"), vector<int>({10}));
    EXPECT_EQ(s.partitionLabels("ababcc"), vector<int>({4, 2}));
    EXPECT_EQ(s.partitionLabels("a"), vector<int>({1}));
    EXPECT_EQ(s.partitionLabels("abc"), vector<int>({1, 1, 1}));
    CHECK_REPORT();
}
