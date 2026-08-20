// Exercise 11-3  --  which pointer moves, and why the other one may stay
//
// Standing at l and r, the container they form is already measured. To get a
// different container you must move one of the two. Which one?
//
// Say height[l] <= height[r]. Keep l and shrink from the right: the width
// (r - l) can only get smaller, and the height min(height[l], height[x]) can
// never exceed height[l], which you already had. So EVERY container that
// keeps l is at most as good as the one you just measured -- l is finished,
// and moving l is the only move that can still improve anything.
//
// That is the whole greedy argument. It does not tell you which container is
// best; it tells you that discarding the shorter line loses nothing.
//
// Rule used below: move l when height[l] <= height[r], otherwise move r.
// (On a tie either side may go, because both are equally finished.)
//
// TIPS
//   string moves;        an empty string
//   moves.push_back('L');   append one char  (moves += 'L' is the same)
//   Compare with height[l] <= height[r]; the walk itself is exercise 2's loop.

#include "check.h"

// Task: run the walk over height and record one letter per iteration: 'L' when
// the left pointer moves, 'R' when the right one does. Do not compute areas.
//   moveSequence({1, 8, 6, 2, 5, 4, 8, 3, 7}) -> "LRRLLLLL"
//   moveSequence({1, 1})                      -> "L"
//   moveSequence({5, 4, 3})                   -> "RR"
// The result always has length n - 1: exactly one pointer moves per iteration,
// and the two pointers start n - 1 apart.
string moveSequence(const vector<int>& height) {
    // TODO: while l < r, move the pointer standing on the shorter line
    // >>>
    string moves;
    int l = 0, r = (int)height.size() - 1;
    while (l < r) {
        if (height[l] <= height[r]) {
            moves.push_back('L');
            ++l;
        } else {
            moves.push_back('R');
            --r;
        }
    }
    return moves;
    // <<<
    // STUB: return "?";
}

int main() {
    EXPECT_EQ(moveSequence(vector<int>({1, 8, 6, 2, 5, 4, 8, 3, 7})),
              string("LRRLLLLL"));
    EXPECT_EQ(moveSequence(vector<int>({1, 1})), string("L"));
    EXPECT_EQ(moveSequence(vector<int>({5, 4, 3})), string("RR"));
    EXPECT_EQ(moveSequence(vector<int>({1, 2, 3})), string("LL"));
    EXPECT_EQ(moveSequence(vector<int>({2, 3, 10, 4})), string("LLR"));
    EXPECT_EQ(moveSequence(vector<int>({5})), string(""));
    CHECK_REPORT();
}
