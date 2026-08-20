// 200. Number of Islands
// https://leetcode.com/problems/number-of-islands/
//
// Fill in the method body, run `.\tools\run.ps1 200 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.

#include "check.h"

// Only for the local test: turns readable rows into the grid type LeetCode uses.
vector<vector<char>> toGrid(const vector<string>& rows) {
    vector<vector<char>> g;
    for (const string& row : rows) {
        g.push_back(vector<char>(row.begin(), row.end()));
    }
    return g;
}

class Solution {
public:
    int numIslands(vector<vector<char>>& grid) {
        // TODO: scan every cell; each unvisited land cell starts one new island,
        // then flood it away with exercise 2 or exercise 3
        // >>>
        int rows = (int)grid.size();
        int cols = (int)grid[0].size();
        static const int dr[4] = {-1, 1, 0, 0};
        static const int dc[4] = {0, 0, -1, 1};
        vector<vector<bool>> visited(rows, vector<bool>(cols, false));
        int islands = 0;
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                if (grid[r][c] != '1' || visited[r][c]) continue;
                ++islands;
                queue<pair<int, int>> q;
                visited[r][c] = true;
                q.push(make_pair(r, c));
                while (!q.empty()) {
                    pair<int, int> cur = q.front();
                    q.pop();
                    for (int k = 0; k < 4; ++k) {
                        int nr = cur.first + dr[k];
                        int nc = cur.second + dc[k];
                        if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) continue;
                        if (grid[nr][nc] != '1' || visited[nr][nc]) continue;
                        visited[nr][nc] = true;
                        q.push(make_pair(nr, nc));
                    }
                }
            }
        }
        return islands;
        // <<<
        // STUB: return -1;
    }
};

int main() {
    Solution s;
    vector<vector<char>> g1 = toGrid({"11110",
                                      "11010",
                                      "11000",
                                      "00000"});
    EXPECT_EQ(s.numIslands(g1), 1);

    vector<vector<char>> g2 = toGrid({"11000",
                                      "11000",
                                      "00100",
                                      "00011"});
    EXPECT_EQ(s.numIslands(g2), 3);

    vector<vector<char>> g3 = toGrid({"000",
                                      "000"});
    EXPECT_EQ(s.numIslands(g3), 0);

    vector<vector<char>> g4 = toGrid({"1"});
    EXPECT_EQ(s.numIslands(g4), 1);

    vector<vector<char>> g5 = toGrid({"101",
                                      "010",
                                      "101"});
    EXPECT_EQ(s.numIslands(g5), 5);

    // A 300 x 300 checkerboard: 45000 one-cell islands, and the run must stay
    // instant. If this one hangs, cells are being pushed more than once.
    vector<string> big;
    for (int r = 0; r < 300; ++r) {
        string row(300, '0');
        for (int c = (r % 2); c < 300; c += 2) row[c] = '1';
        big.push_back(row);
    }
    vector<vector<char>> g6 = toGrid(big);
    EXPECT_EQ(s.numIslands(g6), 45000);

    // Every check above builds its own grid, so a solution that sinks islands by
    // writing '0' into the grid passes here too. Do not call numIslands twice on
    // the same variable unless you are sure your version leaves it untouched.
    CHECK_REPORT();
}
