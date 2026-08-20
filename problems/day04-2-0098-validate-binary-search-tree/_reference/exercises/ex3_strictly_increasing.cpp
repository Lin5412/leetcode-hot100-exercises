// Exercise 98-3  --  the other complete solution, in one line of loop
//
// A binary tree is a BST exactly when its inorder traversal is strictly
// increasing. You already wrote the inorder walk in problem 94, so if you can
// also write this check, you have a second full solution to this problem:
//
//     inorder(root) -> vector<int> -> is it strictly increasing?
//
// "Strictly" is the whole subtlety: [1, 2, 2, 3] must be rejected, because
// duplicate values are not allowed in this problem's definition of a BST.
//
// TIPS
//   for (int i = 1; i < (int)v.size(); ++i) { ... }   compare v[i] with v[i-1]
//   if (v[i] <= v[i - 1]) return false;               <= , not <
//   Start at i = 1, never at i = 0: v[-1] does not exist.
//   Empty and one-element vectors are increasing by definition, and the loop
//   above handles both without a special case.

#include "check.h"

// Task: is every element strictly larger than the one before it?
//   strictlyIncreasing({1, 2, 3}) -> true
//   strictlyIncreasing({1, 2, 2}) -> false
//   strictlyIncreasing({})        -> true
bool strictlyIncreasing(const vector<int>& v) {
    // TODO: one pass over the neighbouring pairs
    // >>>
    for (int i = 1; i < (int)v.size(); ++i) {
        if (v[i] <= v[i - 1]) return false;
    }
    return true;
    // <<<
    // STUB: return false;
}

int main() {
    EXPECT_TRUE(strictlyIncreasing(vector<int>({1, 2, 3})));
    EXPECT_TRUE(strictlyIncreasing(vector<int>({-5, 0, 7, 100})));
    EXPECT_TRUE(strictlyIncreasing(vector<int>({42})));
    EXPECT_TRUE(strictlyIncreasing(vector<int>({})));
    EXPECT_FALSE(strictlyIncreasing(vector<int>({1, 2, 2})));
    EXPECT_FALSE(strictlyIncreasing(vector<int>({3, 1})));
    EXPECT_FALSE(strictlyIncreasing(vector<int>({1, 4, 3, 5})));
    CHECK_REPORT();
}
