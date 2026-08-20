// Exercise 994-1  --  a BFS may start from many places at once
//
// In problem 200 the queue was seeded with one cell. Nothing forces that. A BFS
// is correct as long as the queue always holds the cells of the current frontier
// in the order they were discovered -- and if several cells are at distance 0
// before you start, you simply push them all before entering the loop:
//
//     for every cell that is already rotten:
//         q.push(that cell);
//     while (!q.empty()) { ...the exact same loop as before... }
//
// That is the whole "multi-source BFS" idea. It is not a different algorithm; it
// answers "how far is each cell from the NEAREST source" in one pass, instead of
// running one BFS per source and taking the minimum. Today's minute counter is
// exactly that distance.
//
// This exercise just seeds the queue and then drains it back into a vector, so the
// test can see what went in and in which order. Build it with a queue even
// though a plain push_back into the vector would also pass -- the queue is the
// point.
//
// TIPS
//   queue<pair<int, int>> q;
//   q.push(make_pair(r, c));
//   pair<int, int> cur = q.front();
//   q.pop();
//   out.push_back(cur);
//   Scan the grid row by row, column by column, so the sources come out in
//   row-major order -- a queue hands them back in exactly the order they went in.
//   The rotten cells are the 2s. 1 is fresh, 0 is an empty cell.

#include "check.h"

// Task: push every rotten orange into a queue, then pop them all into a vector.
//   {{2, 1, 1}, {1, 1, 0}}         -> [(0,0)]
//   {{2, 1, 2}, {0, 1, 1}}         -> [(0,0), (0,2)]
vector<pair<int, int>> rottenInOrder(const vector<vector<int>>& grid) {
    // TODO: seed a queue with every 2, then drain it in order
    // >>>
    int rows = (int)grid.size();
    int cols = (int)grid[0].size();
    queue<pair<int, int>> q;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            if (grid[r][c] == 2) q.push(make_pair(r, c));
        }
    }
    vector<pair<int, int>> out;
    while (!q.empty()) {
        out.push_back(q.front());
        q.pop();
    }
    return out;
    // <<<
    // STUB: return {};
}

int main() {
    vector<vector<int>> g1 = {{2, 1, 1}, {1, 1, 0}, {0, 1, 1}};
    vector<pair<int, int>> want1 = {make_pair(0, 0)};
    EXPECT_EQ(rottenInOrder(g1), want1);

    vector<vector<int>> g2 = {{2, 1, 2}, {0, 1, 1}, {2, 0, 1}};
    vector<pair<int, int>> want2 = {make_pair(0, 0), make_pair(0, 2),
                                    make_pair(2, 0)};
    EXPECT_EQ(rottenInOrder(g2), want2);

    vector<vector<int>> g3 = {{0, 2}};
    vector<pair<int, int>> want3 = {make_pair(0, 1)};
    EXPECT_EQ(rottenInOrder(g3), want3);

    vector<vector<int>> g4 = {{2, 2}, {2, 2}};
    vector<pair<int, int>> want4 = {make_pair(0, 0), make_pair(0, 1),
                                    make_pair(1, 0), make_pair(1, 1)};
    EXPECT_EQ(rottenInOrder(g4), want4);

    // No rotten orange at all: the queue stays empty and so does the answer.
    vector<vector<int>> g5 = {{1, 1}, {0, 1}};
    vector<pair<int, int>> want5;
    EXPECT_EQ(rottenInOrder(g5), want5);
    CHECK_REPORT();
}
