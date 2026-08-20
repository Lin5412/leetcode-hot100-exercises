// Exercise 54-2  --  read ONE ring of the matrix, clockwise
//
// The rectangle to read is described by four boundaries, all inclusive:
// rows top..bottom and columns left..right. Its ring is the border of that
// rectangle, and clockwise means four passes:
//
//     1. top row,       left -> right
//     2. right column,  top + 1 -> bottom
//     3. bottom row,    right - 1 -> left
//     4. left column,   bottom - 1 -> top + 1
//
// The +1 / -1 on the endpoints exist so that the corners are not read twice.
//
// THE ONE TRAP. When the rectangle is a single row (top == bottom), pass 3
// would walk that same row backwards and report every value twice. When it is a
// single column (left == right), pass 4 would do the same. So passes 3 and 4
// only happen when the rectangle really has four sides:
//
//     if (top < bottom && left < right) { pass 3; pass 4; }
//
// Passes 1 and 2 need no guard: pass 2 is written so that it walks zero cells
// when top == bottom, because its loop starts at top + 1 and ends at bottom.
//
// TIPS
//   vector<int> out;   out.push_back(matrix[r][c]);
//   forward loop:   for (int c = left; c <= right; ++c) { ... }
//   backward loop:  for (int c = right - 1; c >= left; --c) { ... }
//   A backward loop whose start is already past its end simply runs zero times;
//   you do not need an extra if for that case.

#include "check.h"

// Task: every value on the border of the rectangle rows top..bottom, columns
// left..right, in clockwise order starting at (top, left).
//   matrix = {{1,2,3},{4,5,6},{7,8,9}}
//   ringOrder(matrix, 0, 2, 0, 2) -> [1, 2, 3, 6, 9, 8, 7, 4]   (5 is inside)
//   ringOrder(matrix, 1, 1, 0, 2) -> [4, 5, 6]                  (single row)
vector<int> ringOrder(const vector<vector<int>>& matrix,
                      int top, int bottom, int left, int right) {
    // TODO: the four passes, with the guard in front of passes 3 and 4
    // >>>
    vector<int> out;
    for (int c = left; c <= right; ++c) out.push_back(matrix[top][c]);
    for (int r = top + 1; r <= bottom; ++r) out.push_back(matrix[r][right]);
    if (top < bottom && left < right) {
        for (int c = right - 1; c >= left; --c) out.push_back(matrix[bottom][c]);
        for (int r = bottom - 1; r > top; --r) out.push_back(matrix[r][left]);
    }
    return out;
    // <<<
    // STUB: return {};
}

int main() {
    vector<vector<int>> m = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    EXPECT_EQ(ringOrder(m, 0, 2, 0, 2), vector<int>({1, 2, 3, 6, 9, 8, 7, 4}));
    EXPECT_EQ(ringOrder(m, 1, 1, 1, 1), vector<int>({5}));
    EXPECT_EQ(ringOrder(m, 1, 1, 0, 2), vector<int>({4, 5, 6}));
    EXPECT_EQ(ringOrder(m, 0, 2, 1, 1), vector<int>({2, 5, 8}));
    EXPECT_EQ(ringOrder(m, 0, 1, 0, 1), vector<int>({1, 2, 5, 4}));

    vector<vector<int>> wide = {{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}};
    EXPECT_EQ(ringOrder(wide, 0, 2, 0, 3),
              vector<int>({1, 2, 3, 4, 8, 12, 11, 10, 9, 5}));
    EXPECT_EQ(ringOrder(wide, 1, 1, 1, 2), vector<int>({6, 7}));

    vector<vector<int>> tall = {{1}, {2}, {3}, {4}};
    EXPECT_EQ(ringOrder(tall, 0, 3, 0, 0), vector<int>({1, 2, 3, 4}));
    CHECK_REPORT();
}
