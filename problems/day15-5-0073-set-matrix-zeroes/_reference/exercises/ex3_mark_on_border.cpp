// Exercise 73-3  --  store the marks inside the matrix itself
//
// The obvious way to solve problem 73 is to remember "row 2 must be blanked,
// column 5 must be blanked" in two extra arrays of size m and n. The follow-up
// asks for O(1) extra space, and the trick is that the matrix already contains
// two arrays of exactly those sizes: its own first column (m cells) and its own
// first row (n cells). Use them as the notepad.
//
// So: for every zero found strictly inside the matrix -- row >= 1 and
// column >= 1 -- write a 0 into matrix[row][0] and into matrix[0][column].
// Nothing else changes. The zero itself stays where it is, and zeros that were
// already sitting in row 0 or column 0 are NOT your business in this exercise;
// they need a separate flag, which is dealt with in the real problem.
//
//     1 1 1                1 0 1
//     1 0 1     ----->     0 0 1
//     1 1 1                1 1 1
//
//   the interior zero at (1,1) leaves a mark at (1,0) and at (0,1)
//
// TIPS
//   int rows = (int)matrix.size();
//   int cols = (int)matrix[0].size();
//   for (int r = 1; r < rows; ++r)
//       for (int c = 1; c < cols; ++c)
//           if (matrix[r][c] == 0) { ... }
//   matrix[r][0] = 0;   matrix[0][c] = 0;
//
// Both loops start at 1, not at 0. That single detail is the whole exercise.

#include "check.h"

// Task: for each zero at (r, c) with r >= 1 and c >= 1, record it by zeroing
// matrix[r][0] and matrix[0][c]. Leave every other cell untouched.
void markOnBorder(vector<vector<int>>& matrix) {
    // TODO: scan the interior, mark the first column and the first row
    // >>>
    int rows = (int)matrix.size();
    int cols = (int)matrix[0].size();
    for (int r = 1; r < rows; ++r) {
        for (int c = 1; c < cols; ++c) {
            if (matrix[r][c] == 0) {
                matrix[r][0] = 0;
                matrix[0][c] = 0;
            }
        }
    }
    // <<<
    // STUB: return;
}

int main() {
    vector<vector<int>> a = {{1, 1, 1}, {1, 0, 1}, {1, 1, 1}};
    markOnBorder(a);
    EXPECT_EQ(a, vector<vector<int>>({{1, 0, 1}, {0, 0, 1}, {1, 1, 1}}));

    vector<vector<int>> b = {{1, 2, 3}, {4, 0, 6}, {7, 8, 0}};
    markOnBorder(b);
    EXPECT_EQ(b, vector<vector<int>>({{1, 0, 0}, {0, 0, 6}, {0, 8, 0}}));

    // Zeros living in row 0 or column 0 are none of this function's business.
    vector<vector<int>> c = {{0, 1, 2, 0}, {3, 4, 5, 2}, {1, 3, 1, 5}};
    markOnBorder(c);
    EXPECT_EQ(c, vector<vector<int>>({{0, 1, 2, 0}, {3, 4, 5, 2}, {1, 3, 1, 5}}));

    vector<vector<int>> d = {{9, 9}, {9, 0}};
    markOnBorder(d);
    EXPECT_EQ(d, vector<vector<int>>({{9, 0}, {0, 0}}));
    CHECK_REPORT();
}
