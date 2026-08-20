// Exercise 763-2  --  cutting a walk where the running end catches up with you
//
// Forget letters for a moment. You are given, for every position i, a number
// reach[i] >= i: "if position i is inside the current part, the part must run at
// least to index reach[i]".
//
// Walk i from left to right and keep segEnd = the largest reach seen inside the
// current part. The moment i == segEnd, nothing further back demands more, so
// the part ends exactly here and the next one starts at i + 1.
//
//   reach  = {3, 3, 3, 3, 5, 5}
//   i = 0  segEnd = 3
//   i = 1  segEnd = 3
//   i = 2  segEnd = 3
//   i = 3  segEnd = 3  ->  i == segEnd, cut: length 3 - 0 + 1 = 4
//   i = 4  segEnd = 5
//   i = 5  segEnd = 5  ->  i == segEnd, cut: length 5 - 4 + 1 = 2
//   result {4, 2}
//
// TIPS
//   int segStart = 0;                  index where the current part began
//   int segEnd = 0;                    farthest index the current part must cover
//   segEnd = max(segEnd, reach[i]);
//   out.push_back(i - segStart + 1);   length of a closed interval [segStart, i]
//   segStart = i + 1;                  open the next part
//
// Do not name these `start` / `end`: std::begin and std::end exist and shadowing
// them makes for unreadable errors.

#include "check.h"

// Task: return the length of every part.
//   cutLengths({3, 3, 3, 3, 5, 5}) -> {4, 2}
//   cutLengths({0, 1, 2})          -> {1, 1, 1}
//   cutLengths({2, 2, 2})          -> {3}
vector<int> cutLengths(const vector<int>& reach) {
    // TODO: one pass, cut when i reaches segEnd
    // >>>
    vector<int> out;
    int segStart = 0;
    int segEnd = 0;
    for (int i = 0; i < (int)reach.size(); ++i) {
        segEnd = max(segEnd, reach[i]);
        if (i == segEnd) {
            out.push_back(i - segStart + 1);
            segStart = i + 1;
        }
    }
    return out;
    // <<<
    // STUB: return {};
}

int main() {
    EXPECT_EQ(cutLengths(vector<int>({3, 3, 3, 3, 5, 5})), vector<int>({4, 2}));
    EXPECT_EQ(cutLengths(vector<int>({0, 1, 2})), vector<int>({1, 1, 1}));
    EXPECT_EQ(cutLengths(vector<int>({2, 2, 2})), vector<int>({3}));
    EXPECT_EQ(cutLengths(vector<int>({4, 1, 4, 3, 4})), vector<int>({5}));
    EXPECT_EQ(cutLengths(vector<int>({})), vector<int>({}));
    CHECK_REPORT();
}
