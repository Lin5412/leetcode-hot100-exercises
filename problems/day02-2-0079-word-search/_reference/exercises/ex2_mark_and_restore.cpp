// Exercise 79-2  --  marking a cell as visited, and un-marking it on the way out
//
// A path may not step on the same cell twice, so the search has to remember
// which cells the CURRENT path is standing on. The two lines that matter:
//
//       seen[nr][nc] = true;      // choose
//       dfs(nr, nc, used + 1);    // explore
//       seen[nr][nc] = false;     // un-choose      <-- this is the exercise
//
// Forgetting the un-mark does not crash anything. It just makes every later
// branch believe those cells are still occupied, and you silently lose most of
// your answers. If a search returns far too few results, this line is the first
// suspect.
//
//   dfs(r, c, used):                    // used = how many cells are on the path
//       if used == len: return 1        // a complete path, count it
//       total = 0
//       for each in-bounds neighbour (nr, nc):
//           if seen[nr][nc]: skip
//           mark, total += dfs(nr, nc, used + 1), un-mark
//       return total
//
// TIPS
//   A rows x cols grid of false, i.e. a vector of rows, each row a vector<bool>:
//       vector<vector<bool>> seen(rows, vector<bool>(cols, false));
//   That is the same two-argument constructor as vector<int> v(n, 0): the first
//   argument is how many, the second is the value copied into every slot.
//   Mark the starting cell before the first call, and start the count at 1:
//       seen[0][0] = true;
//       return dfs(0, 0, 1);
//   A recursive lambda that returns a value needs its return type in the
//   function type, and it captures seen by reference:
//       function<int(int, int, int)> dfs = [&](int r, int c, int used) {
//           ...
//       };
//   Direction arrays: same dr / dc as exercise 1.
//   Do not name the accumulator count; that name is taken by std::count and the
//   error you get will not mention it.

#include "check.h"

// Task: how many paths of exactly len cells start at (0, 0), move only between
// side-adjacent cells, and never visit a cell twice?
//   countPaths(2, 2, 1) -> 1     the path that just stands on (0, 0)
//   countPaths(2, 2, 4) -> 2     around the square, clockwise or anticlockwise
int countPaths(int rows, int cols, int len) {
    // TODO: walk with a seen grid, marking and un-marking
    // >>>
    static const int dr[4] = {-1, 1, 0, 0};
    static const int dc[4] = {0, 0, -1, 1};
    vector<vector<bool>> seen(rows, vector<bool>(cols, false));
    function<int(int, int, int)> dfs = [&](int r, int c, int used) {
        if (used == len) return 1;
        int total = 0;
        for (int k = 0; k < 4; ++k) {
            int nr = r + dr[k], nc = c + dc[k];
            if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) continue;
            if (seen[nr][nc]) continue;
            seen[nr][nc] = true;
            total += dfs(nr, nc, used + 1);
            seen[nr][nc] = false;
        }
        return total;
    };
    seen[0][0] = true;
    return dfs(0, 0, 1);
    // <<<
    // STUB: return -1;
}

int main() {
    EXPECT_EQ(countPaths(1, 1, 1), 1);
    EXPECT_EQ(countPaths(2, 2, 1), 1);
    EXPECT_EQ(countPaths(2, 2, 2), 2);
    EXPECT_EQ(countPaths(2, 2, 3), 2);
    EXPECT_EQ(countPaths(2, 2, 4), 2);
    EXPECT_EQ(countPaths(1, 5, 5), 1);
    EXPECT_EQ(countPaths(3, 3, 3), 4);
    EXPECT_EQ(countPaths(3, 4, 4), 9);
    EXPECT_EQ(countPaths(3, 3, 9), 8);
    CHECK_REPORT();
}
