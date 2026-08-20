// Exercise 994-2  --  BFS that records distance, not just "seen"
//
// Problem 200 only needed to know WHETHER a cell had been visited, so a
// vector<vector<bool>> was enough. Here you need to know HOW FAR each cell is,
// and one array can do both jobs:
//
//     vector<vector<int>> dist(rows, vector<int>(cols, -1));
//     dist[r][c] == -1   means "not reached yet"      (this replaces `visited`)
//     dist[r][c] >= 0    means "reached, at that distance"
//
// The distance of a newly discovered cell is always the distance of the cell it
// was discovered from, plus one:
//
//     dist[nr][nc] = dist[r][c] + 1;
//
// and because BFS pops cells in non-decreasing distance order, the first time a
// cell is reached is also the shortest way to reach it. That is the entire
// reason BFS answers shortest-path questions on unweighted graphs; do not try to
// "improve" a distance later, there is nothing to improve.
//
// Mark (write the distance) at PUSH time, exactly like the visited flag in 200.
//
// TIPS
//   vector<vector<int>> dist(rows, vector<int>(cols, -1));
//   dist[sr][sc] = 0;
//   q.push(make_pair(sr, sc));
//   pair<int, int> cur = q.front();
//   q.pop();
//   int nr = cur.first + dr[k];
//   int nc = cur.second + dc[k];
//   if (grid[nr][nc] != 0 || dist[nr][nc] != -1) continue;   wall, or already done
//   dist[nr][nc] = dist[cur.first][cur.second] + 1;
//   Walls keep their -1, and so does anything a wall cuts off.

#include "check.h"

// Task: in a grid where 0 is open and 1 is a wall, return the distance of every
// cell from (sr, sc), measured in 4-directional steps. Unreachable cells and
// walls stay -1. The start is always an open cell.
//   {{0,0,0},{0,1,0},{0,0,0}} from (0,0) -> {{0,1,2},{1,-1,3},{2,3,4}}
vector<vector<int>> bfsDistance(const vector<vector<int>>& grid, int sr, int sc) {
    // TODO: BFS from (sr, sc), writing a distance into every cell you push
    // >>>
    int rows = (int)grid.size();
    int cols = (int)grid[0].size();
    static const int dr[4] = {-1, 1, 0, 0};
    static const int dc[4] = {0, 0, -1, 1};
    vector<vector<int>> dist(rows, vector<int>(cols, -1));
    queue<pair<int, int>> q;
    dist[sr][sc] = 0;
    q.push(make_pair(sr, sc));
    while (!q.empty()) {
        pair<int, int> cur = q.front();
        q.pop();
        for (int k = 0; k < 4; ++k) {
            int nr = cur.first + dr[k];
            int nc = cur.second + dc[k];
            if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) continue;
            if (grid[nr][nc] != 0 || dist[nr][nc] != -1) continue;
            dist[nr][nc] = dist[cur.first][cur.second] + 1;
            q.push(make_pair(nr, nc));
        }
    }
    return dist;
    // <<<
    // STUB: return {};
}

int main() {
    vector<vector<int>> g1 = {{0, 0, 0}, {0, 1, 0}, {0, 0, 0}};
    vector<vector<int>> want1 = {{0, 1, 2}, {1, -1, 3}, {2, 3, 4}};
    EXPECT_EQ(bfsDistance(g1, 0, 0), want1);

    // Same grid, different source.
    vector<vector<int>> want1b = {{2, 3, 4}, {1, -1, 3}, {0, 1, 2}};
    EXPECT_EQ(bfsDistance(g1, 2, 0), want1b);

    // Walls cut the grid in two: the far corner is never reached.
    vector<vector<int>> g2 = {{0, 1}, {1, 0}};
    vector<vector<int>> want2 = {{0, -1}, {-1, -1}};
    EXPECT_EQ(bfsDistance(g2, 0, 0), want2);

    vector<vector<int>> g3 = {{0, 0, 0}};
    vector<vector<int>> want3 = {{2, 1, 0}};
    EXPECT_EQ(bfsDistance(g3, 0, 2), want3);

    vector<vector<int>> g4 = {{0}};
    vector<vector<int>> want4 = {{0}};
    EXPECT_EQ(bfsDistance(g4, 0, 0), want4);
    CHECK_REPORT();
}
