// Exercise 200-2  --  flood fill with recursive DFS, and the visited array
//
// You know what DFS is. This exercise is only about the three mechanical parts that
// a grid DFS needs in C++:
//
// 1. A `visited` array of the same shape as the grid. Without it the recursion
//    walks back into the cell it just came from and never terminates. Mark a
//    cell visited the moment you enter it, never later.
//
//        vector<vector<bool>> visited(rows, vector<bool>(cols, false));
//
// 2. A recursive helper that can see grid / visited / the counter. Same shape as
//    The backtracking lambda from #17: a named std::function so the lambda has a name
//    to call itself with, and [&] so every level shares one visited array.
//
//        function<void(int, int)> dfs = [&](int r, int c) { ... };
//        dfs(sr, sc);
//
// 3. The neighbour loop from exercise 1, with two guards before recursing: inside
//    the grid, and (is land) and (not visited yet).
//
// TIPS
//   int rows = (int)grid.size();
//   int cols = (int)grid[0].size();
//   if (grid[sr][sc] != '1') return 0;        start on water: nothing to flood
//   visited[r][c] = true;
//   ++total;                                  name it total, not count
//   static const int dr[4] = {-1, 1, 0, 0};
//   static const int dc[4] = {0, 0, -1, 1};
//   if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) continue;
//   if (grid[nr][nc] != '1' || visited[nr][nc]) continue;
//   dfs(nr, nc);
//   The cells are CHARACTERS '0' and '1', not the numbers 0 and 1. Comparing
//   against 1 instead of '1' compiles fine and is always false.

#include "check.h"

// Only for the local test: turns readable rows into the grid type LeetCode uses.
vector<vector<char>> toGrid(const vector<string>& rows) {
    vector<vector<char>> g;
    for (const string& row : rows) {
        g.push_back(vector<char>(row.begin(), row.end()));
    }
    return g;
}

// Task: how many land cells ('1') are connected to (sr, sc), counting the start
// itself? Connected means reachable by up/down/left/right steps over land.
// Return 0 when (sr, sc) is water.
int floodSize(const vector<vector<char>>& grid, int sr, int sc) {
    // TODO: mark visited, count, recurse into the four neighbours
    // >>>
    int rows = (int)grid.size();
    int cols = (int)grid[0].size();
    if (grid[sr][sc] != '1') return 0;
    static const int dr[4] = {-1, 1, 0, 0};
    static const int dc[4] = {0, 0, -1, 1};
    vector<vector<bool>> visited(rows, vector<bool>(cols, false));
    int total = 0;
    function<void(int, int)> dfs = [&](int r, int c) {
        visited[r][c] = true;
        ++total;
        for (int k = 0; k < 4; ++k) {
            int nr = r + dr[k];
            int nc = c + dc[k];
            if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) continue;
            if (grid[nr][nc] != '1' || visited[nr][nc]) continue;
            dfs(nr, nc);
        }
    };
    dfs(sr, sc);
    return total;
    // <<<
    // STUB: return -1;
}

int main() {
    vector<vector<char>> g1 = toGrid({"11110",
                                      "11010",
                                      "11000",
                                      "00000"});
    EXPECT_EQ(floodSize(g1, 0, 0), 9);
    EXPECT_EQ(floodSize(g1, 1, 3), 9);
    EXPECT_EQ(floodSize(g1, 3, 3), 0);

    vector<vector<char>> g2 = toGrid({"11000",
                                      "11000",
                                      "00100",
                                      "00011"});
    EXPECT_EQ(floodSize(g2, 0, 0), 4);
    EXPECT_EQ(floodSize(g2, 2, 2), 1);
    EXPECT_EQ(floodSize(g2, 3, 4), 2);

    vector<vector<char>> g3 = toGrid({"1"});
    EXPECT_EQ(floodSize(g3, 0, 0), 1);

    // The grid itself must come back untouched: the caller may still need it.
    EXPECT_EQ(g1[0][0], '1');
    CHECK_REPORT();
}
