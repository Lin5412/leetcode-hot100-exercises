// Exercise 41-1  --  the loop condition of in-place hashing
//
// The plan for the whole problem: with n = v.size(), the answer is always one
// of 1 .. n+1, so only values in 1..n are interesting. Send each such value x to
// index x-1 -- its "home" -- by swapping. Afterwards the first index i whose
// value is not i+1 tells you the answer. The array itself became the hash table,
// hence O(1) extra space.
//
// The hard part is deciding when to keep swapping. Two conditions that look
// right and are not:
//
//   v[i] != i + 1        On [1, 1] at i = 1: the home of value 1 is index 0,
//   1 <= v[i] <= n       which already holds 1. Swapping changes nothing, the
//                        condition stays true, and the loop spins forever.
//
// The condition that terminates adds one clause: only swap if the home slot
// does NOT already hold that value.
//
//       1 <= v[i]  &&  v[i] <= n  &&  v[v[i] - 1] != v[i]
//
// Every swap that does happen puts one more value permanently in its home, so
// across the whole array the swap can fire at most n times -> O(n) in total,
// even though it is a loop inside a loop.
//
// TIPS
//   int n = (int)v.size();
//   int home = v[i] - 1;          the index where the value v[i] belongs
//   1 <= v[i] && v[i] <= n        "in range" -- rules out 0, negatives, and
//                                 anything past the end
//   v[home] != v[i]               "home is not already correct"
//   Evaluate the range test FIRST. && short-circuits, so v[home] is only ever
//   read once home is known to be a legal index. Swapping the two clauses
//   around would index out of bounds on an input like {-5, 2}.

#include "check.h"

// Task: should index i still be swapped? (the three clauses above)
//   needsSwap({3, 4, -1, 1}, 0) -> true   (3 belongs at index 2, which holds -1)
//   needsSwap({1, 1}, 1)        -> false  (1 belongs at index 0, already a 1)
bool needsSwap(const vector<int>& v, int i) {
    // TODO: in range, and the home slot does not already hold this value
    // >>>
    int n = (int)v.size();
    if (v[i] < 1 || v[i] > n) return false;
    int home = v[i] - 1;
    return v[home] != v[i];
    // <<<
    // STUB: return false;
}

int main() {
    EXPECT_TRUE(needsSwap(vector<int>({3, 4, -1, 1}), 0));
    EXPECT_TRUE(needsSwap(vector<int>({2, 1}), 0));
    EXPECT_TRUE(needsSwap(vector<int>({3, 1, 2}), 0));
    EXPECT_FALSE(needsSwap(vector<int>({1, 1}), 1));
    EXPECT_FALSE(needsSwap(vector<int>({1, 2, 3}), 0));
    EXPECT_FALSE(needsSwap(vector<int>({7, 8, 9, 11, 12}), 0));
    EXPECT_FALSE(needsSwap(vector<int>({-5, 2}), 0));
    EXPECT_FALSE(needsSwap(vector<int>({0, 2}), 0));
    CHECK_REPORT();
}
