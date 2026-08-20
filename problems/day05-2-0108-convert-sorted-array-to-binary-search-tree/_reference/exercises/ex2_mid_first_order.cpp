// Exercise 108-2  --  the recursion that a balanced build follows
//
// To turn a sorted array into a BALANCED binary search tree you take the middle
// element as the root, and then do the same thing to the two halves. This exercise
// runs exactly that recursion but only records the values in the order they are
// visited. No nodes yet.
//
//   go(lo, hi):
//       if lo > hi: return                     the empty range, nothing to do
//       mid = middle index of [lo, hi]
//       record v[mid]
//       go(lo, mid - 1)                        everything left of the middle
//       go(mid + 1, hi)                        everything right of the middle
//
// The order you get out is the preorder of the tree the real problem builds, so
// getting this exercise green means your ranges are right.
//
// TIPS -- a recursive helper with two parameters
//   function<void(int, int)> go = [&](int lo, int hi) {
//       ...
//       go(lo, mid - 1);
//       go(mid + 1, hi);
//   };
//   go(0, (int)v.size() - 1);
// `[&]` captures v and res by reference, so every level shares them. The named
// std::function variable is what lets the lambda call itself.
// A free helper function taking (v, lo, hi, res) works just as well.

#include "check.h"

// Task: visit the range [0, v.size() - 1] the way the skeleton above does and
// return the values in visit order.
//   midFirstOrder({-10, -3, 0, 5, 9})  ->  [0, -10, -3, 5, 9]
//   midFirstOrder({1, 2, 3, 4})        ->  [2, 1, 3, 4]
//   midFirstOrder({})                  ->  []
vector<int> midFirstOrder(const vector<int>& v) {
    // TODO: run the skeleton above
    // >>>
    vector<int> res;
    function<void(int, int)> go = [&](int lo, int hi) {
        if (lo > hi) return;
        int mid = lo + (hi - lo) / 2;
        res.push_back(v[mid]);
        go(lo, mid - 1);
        go(mid + 1, hi);
    };
    go(0, (int)v.size() - 1);
    return res;
    // <<<
    // STUB: return {};
}

int main() {
    EXPECT_EQ(midFirstOrder(vector<int>({-10, -3, 0, 5, 9})),
              vector<int>({0, -10, -3, 5, 9}));
    EXPECT_EQ(midFirstOrder(vector<int>({1, 2, 3, 4})),
              vector<int>({2, 1, 3, 4}));
    EXPECT_EQ(midFirstOrder(vector<int>({1, 3})), vector<int>({1, 3}));
    EXPECT_EQ(midFirstOrder(vector<int>({7})), vector<int>({7}));
    EXPECT_EQ(midFirstOrder(vector<int>({})), vector<int>({}));
    CHECK_REPORT();
}
