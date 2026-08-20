// Exercise 79-1  --  stepping to the four neighbours of a grid cell
//
// Every grid search you will ever write starts here: from cell (r, c), visit
// (r-1, c), (r+1, c), (r, c-1), (r, c+1), and skip the ones that fall off the
// board. Writing the four cases out by hand is how off-by-one bugs get in; the
// standard trick is a pair of direction arrays and one loop.
//
// TIPS
//   static const int dr[4] = {-1, 1, 0, 0};      up, down, left, right
//   static const int dc[4] = {0, 0, -1, 1};
//   for (int k = 0; k < 4; ++k) {
//       int nr = r + dr[k], nc = c + dc[k];
//       if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) continue;
//       ...
//   }
//   dr and dc must line up index by index: dr[k] and dc[k] together are one
//   step. `static const` keeps the tables from being rebuilt on every call.
//
//   A grid is a vector of rows, each row a vector<char>:
//       int rows = (int)board.size();
//       int cols = (int)board[0].size();
//       char ch = board[r][c];
//   Both size() calls are unsigned; cast to int, otherwise comparing them
//   against an int warns and `nr >= board.size()` behaves strangely for nr < 0.
//   All four bounds must be checked. Testing only nr and forgetting nc reads a
//   neighbouring row's memory and the program keeps running with wrong values.

#include "check.h"

// Task: the characters of the in-bounds neighbours of (r, c), in the order
// up, down, left, right.
//   board = {{'A', 'B'},
//            {'C', 'D'}}
//   neighbors(board, 0, 0) -> ['C', 'B']       up and left are off the board
vector<char> neighbors(const vector<vector<char>>& board, int r, int c) {
    // TODO: try the four steps, keep the ones that stay on the board
    // >>>
    static const int dr[4] = {-1, 1, 0, 0};
    static const int dc[4] = {0, 0, -1, 1};
    int rows = (int)board.size();
    int cols = (int)board[0].size();
    vector<char> out;
    for (int k = 0; k < 4; ++k) {
        int nr = r + dr[k], nc = c + dc[k];
        if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) continue;
        out.push_back(board[nr][nc]);
    }
    return out;
    // <<<
    // STUB: return {};
}

int main() {
    vector<vector<char>> board = {{'A', 'B'}, {'C', 'D'}};
    EXPECT_EQ(neighbors(board, 0, 0), vector<char>({'C', 'B'}));
    EXPECT_EQ(neighbors(board, 0, 1), vector<char>({'D', 'A'}));
    EXPECT_EQ(neighbors(board, 1, 1), vector<char>({'B', 'C'}));
    vector<vector<char>> column = {{'X'}, {'Y'}, {'Z'}};
    EXPECT_EQ(neighbors(column, 1, 0), vector<char>({'X', 'Z'}));
    EXPECT_EQ(neighbors(column, 0, 0), vector<char>({'Y'}));
    vector<vector<char>> wide = {{'P', 'Q', 'R'}};
    EXPECT_EQ(neighbors(wide, 0, 1), vector<char>({'P', 'R'}));
    vector<vector<char>> single = {{'S'}};
    EXPECT_EQ(neighbors(single, 0, 0), vector<char>({}));
    CHECK_REPORT();
}
