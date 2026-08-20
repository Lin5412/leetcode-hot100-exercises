// Exercise 64-3  --  reading a route out of a finished table
//
// A DP table answers more than the number it was built for. This problem only
// asks for the minimum sum, but the same table also says WHICH path achieves it,
// and recovering it is a standard follow-up question in interviews.
//
// The method is to walk backwards from the goal. Standing on (r, c), the value
// dp[r][c] was produced by whichever predecessor had the smaller table value, so
// step onto that one and repeat until you reach (0, 0). The path comes out in
// reverse, so turn it around at the end.
//
//     r == 0            only the left neighbour exists  -> --c
//     c == 0            only the one above exists       -> --r
//     otherwise         go to the smaller of dp[r-1][c] and dp[r][c-1]
//
// `costTable` below is given: it fills the table the slow honest way, by plain
// recursion with no memo, so it is exponential and only survives the tiny grids
// used here. Treat it as a black box that hands you a correct table -- writing
// the fast version of it is the real problem. (That recursion is also exactly
// the transition of exercise 2, which is a good hint about how the two relate:
// memoise it and you have the DP, as in #70 exercises 1 and 2.)
//
// TIPS
//   vector<vector<int>> dp = costTable(grid);
//   int r = (int)grid.size() - 1;
//   int c = (int)grid[0].size() - 1;       start at the bottom-right corner
//   vector<int> path;
//   path.push_back(grid[r][c]);
//   reverse(path.begin(), path.end());     from <algorithm>, in place, returns
//                                          nothing -- do not write
//                                          path = reverse(...)
//   The tests contain no ties, so the two neighbours never have equal values on
//   a decision you have to make.

#include "check.h"

int slowCost(const vector<vector<int>>& grid, int r, int c) {
    if (r == 0 && c == 0) return grid[0][0];
    int best = -1;
    if (r > 0) best = slowCost(grid, r - 1, c);
    if (c > 0) {
        int viaLeft = slowCost(grid, r, c - 1);
        if (best == -1 || viaLeft < best) best = viaLeft;
    }
    return grid[r][c] + best;
}

vector<vector<int>> costTable(const vector<vector<int>>& grid) {
    int m = (int)grid.size();
    int n = (int)grid[0].size();
    vector<vector<int>> dp(m, vector<int>(n, 0));
    for (int r = 0; r < m; ++r) {
        for (int c = 0; c < n; ++c) {
            dp[r][c] = slowCost(grid, r, c);
        }
    }
    return dp;
}

// Task: the grid values along a cheapest path, from the top-left corner to the
// bottom-right one.
//   [[1, 2, 3], [4, 5, 6]] -> [1, 2, 3, 6]
vector<int> minPath(const vector<vector<int>>& grid) {
    // TODO: walk from the bottom-right corner back to (0, 0), then reverse
    // >>>
    vector<vector<int>> dp = costTable(grid);
    int r = (int)grid.size() - 1;
    int c = (int)grid[0].size() - 1;
    vector<int> path;
    while (true) {
        path.push_back(grid[r][c]);
        if (r == 0 && c == 0) break;
        if (r == 0) {
            --c;
        } else if (c == 0) {
            --r;
        } else if (dp[r - 1][c] < dp[r][c - 1]) {
            --r;
        } else {
            --c;
        }
    }
    reverse(path.begin(), path.end());
    return path;
    // <<<
    // STUB: return {};
}

int main() {
    vector<vector<int>> g1 = {{1, 3, 1}, {1, 5, 1}, {4, 2, 1}};
    EXPECT_EQ(minPath(g1), vector<int>({1, 3, 1, 1, 1}));

    vector<vector<int>> g2 = {{1, 2, 3}, {4, 5, 6}};
    EXPECT_EQ(minPath(g2), vector<int>({1, 2, 3, 6}));

    vector<vector<int>> g3 = {{7}};
    EXPECT_EQ(minPath(g3), vector<int>({7}));

    vector<vector<int>> g4 = {{1, 2, 3, 4}};
    EXPECT_EQ(minPath(g4), vector<int>({1, 2, 3, 4}));

    vector<vector<int>> g5 = {{1}, {2}, {3}};
    EXPECT_EQ(minPath(g5), vector<int>({1, 2, 3}));

    vector<vector<int>> g6 = {{1, 9}, {1, 1}};
    EXPECT_EQ(minPath(g6), vector<int>({1, 1, 1}));
    CHECK_REPORT();
}
