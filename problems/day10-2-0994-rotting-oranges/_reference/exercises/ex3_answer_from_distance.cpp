// Exercise 994-3  --  reading the answer off the finished distance grid
//
// Suppose the BFS is done and every cell carries the minute at which it turns
// rotten (-1 = never reached, which is what an empty cell or a walled-off fresh
// orange keeps). The question "how many minutes until no fresh orange is left"
// is then a single scan, and it has three outcomes:
//
//   - some cell is FRESH (grid == 1) and its distance is -1
//         -> that orange never rots, return -1
//   - no cell is fresh at all
//         -> return 0, nothing had to happen; this is the case the statement
//            calls out explicitly and the one most people get wrong
//   - otherwise
//         -> the answer is the LARGEST distance among the fresh cells, because
//            the process ends when the last of them turns
//
// Cells that are 0 (empty) or 2 (already rotten) contribute nothing, whatever
// their distance says. Only fresh cells are asked about.
//
// TIPS
//   int best = 0;
//   if (grid[r][c] != 1) continue;
//   if (dist[r][c] == -1) return -1;
//   best = max(best, dist[r][c]);
//   return best;
//   Starting `best` at 0 handles the "no fresh oranges" case for free: the loop
//   simply never updates it. Do not name it `max`, that is std::max.

#include "check.h"

// Task: given the original grid (0 empty, 1 fresh, 2 rotten) and the minute at
// which each cell is reached by the rot (-1 = never), return the answer to the
// original problem.
//   grid {{2,1,1},{1,1,0},{0,1,1}}, dist {{0,1,2},{1,2,-1},{-1,3,4}} -> 4
int answerFromDistance(const vector<vector<int>>& grid,
                       const vector<vector<int>>& dist) {
    // TODO: one scan over the fresh cells
    // >>>
    int rows = (int)grid.size();
    int cols = (int)grid[0].size();
    int best = 0;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            if (grid[r][c] != 1) continue;
            if (dist[r][c] == -1) return -1;
            best = max(best, dist[r][c]);
        }
    }
    return best;
    // <<<
    // STUB: return -2;
}

int main() {
    vector<vector<int>> g1 = {{2, 1, 1}, {1, 1, 0}, {0, 1, 1}};
    vector<vector<int>> d1 = {{0, 1, 2}, {1, 2, -1}, {-1, 3, 4}};
    EXPECT_EQ(answerFromDistance(g1, d1), 4);

    // The fresh orange at (2,0) is cut off, so the answer is -1 even though
    // every other orange rots quickly.
    vector<vector<int>> g2 = {{2, 1, 1}, {0, 1, 1}, {1, 0, 1}};
    vector<vector<int>> d2 = {{0, 1, 2}, {-1, 2, 3}, {-1, -1, 4}};
    EXPECT_EQ(answerFromDistance(g2, d2), -1);

    // No fresh orange anywhere.
    vector<vector<int>> g3 = {{0, 2}};
    vector<vector<int>> d3 = {{-1, 0}};
    EXPECT_EQ(answerFromDistance(g3, d3), 0);

    // No rotten orange and one fresh one: nothing can ever start.
    vector<vector<int>> g4 = {{1, 1}};
    vector<vector<int>> d4 = {{-1, -1}};
    EXPECT_EQ(answerFromDistance(g4, d4), -1);

    // Already-rotten cells with distance 0 do not make the answer 0 by mistake.
    vector<vector<int>> g5 = {{2, 1}, {1, 1}};
    vector<vector<int>> d5 = {{0, 1}, {1, 2}};
    EXPECT_EQ(answerFromDistance(g5, d5), 2);

    // An empty cell that was never reached is not a problem.
    vector<vector<int>> g6 = {{2, 0}, {0, 0}};
    vector<vector<int>> d6 = {{0, -1}, {-1, -1}};
    EXPECT_EQ(answerFromDistance(g6, d6), 0);
    CHECK_REPORT();
}
