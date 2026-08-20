// 56. Merge Intervals
// https://leetcode.com/problems/merge-intervals/
//
// Fill in the method body, run `.\tools\run.ps1 56 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.
//
// Sort by left endpoint (ex1). Then sweep once with the append-or-grow shape of
// ex3, using the test and the merge of ex2. Sorting is what makes a single pass
// enough: once the starts are ordered, an interval can only ever interact with
// the one currently at the back of the result.

#include "check.h"

class Solution {
public:
    vector<vector<int>> merge(vector<vector<int>>& intervals) {
        // TODO: sort by intervals[i][0], then sweep appending or extending
        // >>>
        sort(intervals.begin(), intervals.end(),
             [](const vector<int>& a, const vector<int>& b) { return a[0] < b[0]; });
        vector<vector<int>> res;
        for (const vector<int>& iv : intervals) {
            if (res.empty() || res.back()[1] < iv[0]) {
                res.push_back(iv);
            } else {
                res.back()[1] = max(res.back()[1], iv[1]);
            }
        }
        return res;
        // <<<
        // STUB: return {};
    }
};

int main() {
    Solution s;

    vector<vector<int>> a = {{1, 3}, {2, 6}, {8, 10}, {15, 18}};
    EXPECT_EQ(s.merge(a), vector<vector<int>>({{1, 6}, {8, 10}, {15, 18}}));

    vector<vector<int>> b = {{1, 4}, {4, 5}};
    EXPECT_EQ(s.merge(b), vector<vector<int>>({{1, 5}}));

    vector<vector<int>> c = {{4, 7}, {1, 4}};
    EXPECT_EQ(s.merge(c), vector<vector<int>>({{1, 7}}));

    vector<vector<int>> d = {{1, 10}, {2, 3}, {4, 5}};
    EXPECT_EQ(s.merge(d), vector<vector<int>>({{1, 10}}));

    vector<vector<int>> e = {{1, 4}, {0, 4}};
    EXPECT_EQ(s.merge(e), vector<vector<int>>({{0, 4}}));

    vector<vector<int>> f = {{5, 5}};
    EXPECT_EQ(s.merge(f), vector<vector<int>>({{5, 5}}));

    vector<vector<int>> g = {{2, 3}, {5, 5}, {2, 2}, {3, 4}, {3, 4}};
    EXPECT_EQ(s.merge(g), vector<vector<int>>({{2, 4}, {5, 5}}));

    CHECK_REPORT();
}
