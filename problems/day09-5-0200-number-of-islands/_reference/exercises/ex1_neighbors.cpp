// Exercise 200-1  --  the direction array, and the bounds check
//
// Every grid search you will ever write repeats the same two lines. Learn them
// once here and stop thinking about them.
//
// The four 4-directional moves are stored as two parallel arrays, one for the
// row delta and one for the column delta, so that "try all four neighbours"
// becomes a single for loop instead of four copy-pasted blocks:
//
//     static const int dr[4] = {-1, 1, 0, 0};      up, down, left, right
//     static const int dc[4] = {0, 0, -1, 1};
//     for (int k = 0; k < 4; ++k) {
//         int nr = r + dr[k];
//         int nc = c + dc[k];
//         ...
//     }
//
// And the guard, which must come BEFORE any grid[nr][nc] access, because
// vector::operator[] does not check anything and reading out of range is
// undefined behaviour, not an exception:
//
//     if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) continue;
//
// TIPS
//   vector<pair<int, int>> out;
//   out.push_back(make_pair(nr, nc));
//       make_pair builds a pair<int, int>; out.push_back({nr, nc}) also works.
//   `static const` in front of the two arrays means they are built once for the
//   whole program instead of on every call. Diagonal moves are NOT included:
//   this problem connects cells horizontally and vertically only.

#include "check.h"

// Task: return the in-bounds 4-directional neighbours of (r, c) in a rows x cols
// grid, in the order up, down, left, right.
//   neighborsOf(3, 3, 1, 1) -> [(0,1), (2,1), (1,0), (1,2)]
//   neighborsOf(3, 3, 0, 0) -> [(1,0), (0,1)]        up and left fall off
vector<pair<int, int>> neighborsOf(int rows, int cols, int r, int c) {
    // TODO: loop over the four deltas, keep the ones inside the grid
    // >>>
    static const int dr[4] = {-1, 1, 0, 0};
    static const int dc[4] = {0, 0, -1, 1};
    vector<pair<int, int>> out;
    for (int k = 0; k < 4; ++k) {
        int nr = r + dr[k];
        int nc = c + dc[k];
        if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) continue;
        out.push_back(make_pair(nr, nc));
    }
    return out;
    // <<<
    // STUB: return {};
}

int main() {
    vector<pair<int, int>> want1 = {make_pair(0, 1), make_pair(2, 1),
                                    make_pair(1, 0), make_pair(1, 2)};
    EXPECT_EQ(neighborsOf(3, 3, 1, 1), want1);

    vector<pair<int, int>> want2 = {make_pair(1, 0), make_pair(0, 1)};
    EXPECT_EQ(neighborsOf(3, 3, 0, 0), want2);

    vector<pair<int, int>> want3 = {make_pair(1, 2), make_pair(2, 1)};
    EXPECT_EQ(neighborsOf(3, 3, 2, 2), want3);

    vector<pair<int, int>> want4 = {make_pair(0, 0), make_pair(2, 0)};
    EXPECT_EQ(neighborsOf(3, 1, 1, 0), want4);

    vector<pair<int, int>> want5;
    EXPECT_EQ(neighborsOf(1, 1, 0, 0), want5);
    CHECK_REPORT();
}
