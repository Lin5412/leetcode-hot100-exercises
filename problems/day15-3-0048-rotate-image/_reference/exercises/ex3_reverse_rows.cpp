// Exercise 48-3  --  reverse every row of a matrix in place
//
//     1 4 7            7 4 1
//     2 5 8    --->    8 5 2
//     3 6 9            9 6 3
//
// TIPS
//   reverse(v.begin(), v.end());     reverse a whole vector, from <algorithm>
//   matrix[r]                        row r, itself a vector<int>
//   reverse(matrix[r].begin(), matrix[r].end());
//
//   Or with a range-for. The & is not decoration here:
//       for (vector<int>& row : matrix) reverse(row.begin(), row.end());
//       for (auto& row : matrix)        reverse(row.begin(), row.end());
//   Without the & you get a COPY of each row, reverse the copy, throw it away,
//   and the matrix comes back untouched. Whenever a range-for is supposed to
//   modify the container, the loop variable must be a reference.
//
//   The rows do not have to be as long as the number of rows: this works on any
//   m x n matrix, not only square ones.

#include "check.h"

// Task: reverse each row of matrix, in place.
//   {{1,2,3},{4,5,6}}  becomes  {{3,2,1},{6,5,4}}
void reverseRows(vector<vector<int>>& matrix) {
    // TODO: reverse every row
    // >>>
    for (vector<int>& row : matrix) {
        reverse(row.begin(), row.end());
    }
    // <<<
    // STUB: return;
}

int main() {
    vector<vector<int>> a = {{1, 2, 3}, {4, 5, 6}};
    reverseRows(a);
    EXPECT_EQ(a, vector<vector<int>>({{3, 2, 1}, {6, 5, 4}}));

    vector<vector<int>> b = {{1, 4, 7}, {2, 5, 8}, {3, 6, 9}};
    reverseRows(b);
    EXPECT_EQ(b, vector<vector<int>>({{7, 4, 1}, {8, 5, 2}, {9, 6, 3}}));

    vector<vector<int>> c = {{1, 2}, {3, 4}, {5, 6}, {7, 8}};
    reverseRows(c);
    EXPECT_EQ(c, vector<vector<int>>({{2, 1}, {4, 3}, {6, 5}, {8, 7}}));
    CHECK_REPORT();
}
