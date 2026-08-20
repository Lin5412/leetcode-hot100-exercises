// Exercise 200-3  --  the same flood fill with a queue instead of recursion
//
// Identical task to exercise 2, identical answers. The point is the STL queue and
// the one rule that makes a BFS correct.
//
// std::queue is deliberately tiny; these five calls are all of it:
//
//     queue<pair<int, int>> q;
//     q.push(make_pair(sr, sc));       put one cell in
//     q.empty()                        true when nothing is left
//     q.front()                        look at the oldest element, does NOT remove it
//     q.pop()                          remove the oldest element, returns NOTHING
//
// front() and pop() are two separate calls: you must read the element before you
// pop it. `pair<int, int> cur = q.front(); q.pop();` is the standard opening of
// every BFS loop you will write.
//
// THE RULE: mark a cell visited when you PUSH it, not when you pop it. Otherwise
// a cell with two visited neighbours gets pushed twice, is counted twice, and on
// a 300 x 300 grid the queue explodes. This is the single most common BFS bug.
//
// TIPS
//   pair<int, int> cur = q.front();
//   q.pop();
//   int r = cur.first;
//   int c = cur.second;
//       or, C++17 structured binding, same thing in one line:
//   auto [r, c] = cur;
//   visited[nr][nc] = true;
//   q.push(make_pair(nr, nc));
//   Do not forget to mark and count the START cell before the loop begins.
//   Bounds guard and the '1' comparison are exactly as in exercises 1 and 2.

#include "check.h"

// Only for the local test: turns readable rows into the grid type LeetCode uses.
vector<vector<char>> toGrid(const vector<string>& rows) {
    vector<vector<char>> g;
    for (const string& row : rows) {
        g.push_back(vector<char>(row.begin(), row.end()));
    }
    return g;
}

// Task: same as exercise 2, but with a queue. How many land cells are connected to
// (sr, sc)? Return 0 when (sr, sc) is water.
int floodSizeBfs(const vector<vector<char>>& grid, int sr, int sc) {
    // TODO: seed the queue with the start, then drain it
    // >>>
    int rows = (int)grid.size();
    int cols = (int)grid[0].size();
    if (grid[sr][sc] != '1') return 0;
    static const int dr[4] = {-1, 1, 0, 0};
    static const int dc[4] = {0, 0, -1, 1};
    vector<vector<bool>> visited(rows, vector<bool>(cols, false));
    queue<pair<int, int>> q;
    visited[sr][sc] = true;
    q.push(make_pair(sr, sc));
    int total = 0;
    while (!q.empty()) {
        pair<int, int> cur = q.front();
        q.pop();
        ++total;
        for (int k = 0; k < 4; ++k) {
            int nr = cur.first + dr[k];
            int nc = cur.second + dc[k];
            if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) continue;
            if (grid[nr][nc] != '1' || visited[nr][nc]) continue;
            visited[nr][nc] = true;
            q.push(make_pair(nr, nc));
        }
    }
    return total;
    // <<<
    // STUB: return -1;
}

int main() {
    vector<vector<char>> g1 = toGrid({"11110",
                                      "11010",
                                      "11000",
                                      "00000"});
    EXPECT_EQ(floodSizeBfs(g1, 0, 0), 9);
    EXPECT_EQ(floodSizeBfs(g1, 1, 3), 9);
    EXPECT_EQ(floodSizeBfs(g1, 3, 3), 0);

    vector<vector<char>> g2 = toGrid({"11000",
                                      "11000",
                                      "00100",
                                      "00011"});
    EXPECT_EQ(floodSizeBfs(g2, 0, 0), 4);
    EXPECT_EQ(floodSizeBfs(g2, 2, 2), 1);
    EXPECT_EQ(floodSizeBfs(g2, 3, 4), 2);

    // One long snake: 30 cells, and every one of them must be counted once.
    vector<vector<char>> g3 = toGrid({"111111111111111",
                                      "111111111111111"});
    EXPECT_EQ(floodSizeBfs(g3, 0, 0), 30);
    CHECK_REPORT();
}
