// Exercise 41-2  --  keep swapping until index i is settled
//
// `needsSwap` from exercise 1 is written out for you below. Use it.
//
// One index at a time: while index i still needs a swap, send v[i] home. The
// slot i then receives whatever was living in that home, which may itself need
// to go somewhere else, so the process repeats until v[i] is either out of
// range or already correct.
//
//   {3, 4, -1, 1}, i = 0   3 goes to index 2, -1 comes back, -1 is out of
//                          range -> stop.   result {-1, 4, 3, 1}
//   {3, 1, 2}, i = 0       3 -> index 2, gets 2 back; 2 -> index 1, gets 1
//                          back; 1 is already home -> stop.  result {1, 2, 3}
//
// TIPS
//   while (needsSwap(v, i)) { ... }        one while loop, nothing else
//   int home = v[i] - 1;
//   swap(v[i], v[home]);                   <utility>, exchanges the two slots
//   Compute `home` into a named variable before swapping. Writing
//   swap(v[i], v[v[i] - 1]) directly happens to work in C++, but it is one of
//   those lines nobody can re-read with confidence -- do not train the habit.
//   `home` must be recomputed on every pass of the loop, because v[i] changed.

#include "check.h"

bool needsSwap(const vector<int>& v, int i) {
    int n = (int)v.size();
    if (v[i] < 1 || v[i] > n) return false;
    return v[v[i] - 1] != v[i];
}

// Task: return v after index i has been settled.
//   settle({3, 4, -1, 1}, 0) -> {-1, 4, 3, 1}
//   settle({3, 1, 2}, 0)     -> {1, 2, 3}
vector<int> settle(vector<int> v, int i) {
    // TODO: swap v[i] home for as long as needsSwap says so
    // >>>
    while (needsSwap(v, i)) {
        int home = v[i] - 1;
        swap(v[i], v[home]);
    }
    return v;
    // <<<
    // STUB: return v;
}

int main() {
    EXPECT_EQ(settle(vector<int>({3, 4, -1, 1}), 0), vector<int>({-1, 4, 3, 1}));
    EXPECT_EQ(settle(vector<int>({3, 1, 2}), 0), vector<int>({1, 2, 3}));
    EXPECT_EQ(settle(vector<int>({2, 1}), 0), vector<int>({1, 2}));
    EXPECT_EQ(settle(vector<int>({4, 3, 2, 1}), 0), vector<int>({1, 3, 2, 4}));
    EXPECT_EQ(settle(vector<int>({1, 1}), 1), vector<int>({1, 1}));
    EXPECT_EQ(settle(vector<int>({7, 8}), 0), vector<int>({7, 8}));
    CHECK_REPORT();
}
