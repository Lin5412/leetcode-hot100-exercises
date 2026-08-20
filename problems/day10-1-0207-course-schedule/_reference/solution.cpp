// 207. Course Schedule
// https://leetcode.com/problems/course-schedule/
//
// Fill in the method body, run `.\tools\run.ps1 207 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.

#include "check.h"

class Solution {
public:
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        // TODO: exercise 1 + exercise 2 build the two arrays, exercise 3 peels them
        // >>>
        vector<vector<int>> adj(numCourses);
        vector<int> indeg(numCourses, 0);
        for (const vector<int>& p : prerequisites) {
            adj[p[1]].push_back(p[0]);
            ++indeg[p[0]];
        }
        queue<int> q;
        for (int v = 0; v < numCourses; ++v) {
            if (indeg[v] == 0) q.push(v);
        }
        int removed = 0;
        while (!q.empty()) {
            int v = q.front();
            q.pop();
            ++removed;
            for (int nxt : adj[v]) {
                --indeg[nxt];
                if (indeg[nxt] == 0) q.push(nxt);
            }
        }
        return removed == numCourses;
        // <<<
        // STUB: return false;
    }
};

int main() {
    Solution s;
    vector<vector<int>> e1 = {{1, 0}};
    EXPECT_TRUE(s.canFinish(2, e1));

    vector<vector<int>> e2 = {{1, 0}, {0, 1}};
    EXPECT_FALSE(s.canFinish(2, e2));

    vector<vector<int>> e3;
    EXPECT_TRUE(s.canFinish(1, e3));

    vector<vector<int>> e4 = {{1, 0}, {2, 1}, {3, 2}};
    EXPECT_TRUE(s.canFinish(4, e4));

    vector<vector<int>> e5 = {{1, 0}, {2, 1}, {0, 2}};
    EXPECT_FALSE(s.canFinish(3, e5));

    vector<vector<int>> e6 = {{1, 0}, {2, 0}, {3, 1}, {3, 2}};
    EXPECT_TRUE(s.canFinish(4, e6));

    // A cycle among 1 and 2, with 0 and 3 outside it.
    vector<vector<int>> e7 = {{1, 0}, {2, 1}, {1, 2}};
    EXPECT_FALSE(s.canFinish(4, e7));

    // 2000 courses in one long chain: must stay instant.
    vector<vector<int>> chain;
    for (int i = 1; i < 2000; ++i) chain.push_back(vector<int>({i, i - 1}));
    EXPECT_TRUE(s.canFinish(2000, chain));
    CHECK_REPORT();
}
