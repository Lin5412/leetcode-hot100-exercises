// Exercise 155-1  --  the minimum of every prefix
//
// A MinStack has to answer "the smallest value currently in the stack" in O(1).
// Whatever is on top of the stack, that answer is the minimum of everything at
// or below it -- a prefix minimum of the push order. This exercise just computes
// that sequence, so you can see that it is one number per pushed element, and
// that it never has to be recomputed: each entry is min(previous entry, new
// value).
//
// That is the whole design of #155: alongside the values, store this sequence,
// and since it grows and shrinks with the same pushes and pops, store it in a
// second stack.
//
// TIPS
//   vector<int> res;               res.push_back(x);
//   int low = v[0];                start from the first element, not from 0 --
//                                  the values can all be negative
//   if (x < low) low = x;          or low = min(low, x); from <algorithm>
//   v.empty()                      guard first, v[0] on an empty vector is UB
//   Do not name the variable min: with `using namespace std;` it collides with
//   std::min and the compiler error will point somewhere else entirely.

#include "check.h"

// Task: runningMin(v)[i] = the minimum of v[0..i].
//   runningMin({-2, 0, -3}) -> [-2, -2, -3]
//   runningMin({5, 4, 4, 9}) -> [5, 4, 4, 4]
//   runningMin({}) -> []
vector<int> runningMin(const vector<int>& v) {
    // TODO: carry the smallest value seen so far, record it once per element
    // >>>
    vector<int> res;
    if (v.empty()) return res;
    int low = v[0];
    for (int x : v) {
        if (x < low) low = x;
        res.push_back(low);
    }
    return res;
    // <<<
    // STUB: return {};
}

int main() {
    EXPECT_EQ(runningMin(vector<int>({-2, 0, -3})), vector<int>({-2, -2, -3}));
    EXPECT_EQ(runningMin(vector<int>({5, 4, 4, 9})), vector<int>({5, 4, 4, 4}));
    EXPECT_EQ(runningMin(vector<int>({1, 2, 3})), vector<int>({1, 1, 1}));
    EXPECT_EQ(runningMin(vector<int>({7})), vector<int>({7}));
    EXPECT_EQ(runningMin(vector<int>({})), vector<int>({}));
    CHECK_REPORT();
}
