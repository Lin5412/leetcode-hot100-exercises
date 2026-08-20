// Exercise 98-2  --  carrying a range down the recursion
//
// The fix for exercise 1 is to hand each recursive call the interval its whole
// subtree must stay inside. This exercise practises only the carrying: the same
// interval goes down unchanged. Narrowing it is what the real problem adds.
//
// Why long long: node values may be as large as 2^31 - 1 or as small as
// -2^31, so an int interval has no value left to mean "no bound at all". Using
// long long for the two bounds sidesteps the whole issue, and LLONG_MIN /
// LLONG_MAX are the natural "unbounded" starting values.
//
// TIPS
//   bool allInRange(TreeNode* root, long long lo, long long hi)
//   long long is a wider integer type; comparing it against an int is fine.
//   LLONG_MIN, LLONG_MAX      its extremes, from <climits> (check.h has it)
//   root->val <= lo || root->val >= hi     out of the OPEN interval (lo, hi)
//   Recurse with the bounds passed straight through:
//       return allInRange(root->left, lo, hi) && allInRange(root->right, lo, hi);
//   Empty tree: nothing violates anything, so return true.

#include "check.h"

// Task: is every value in the tree strictly between lo and hi?
// Strictly: a node equal to lo or to hi fails.
//   the tree {5, 1, 4} with lo = 0, hi = 10 -> true
//   the tree {5, 1, 4} with lo = 3, hi = 10 -> false   (1 is not > 3)
bool allInRange(TreeNode* root, long long lo, long long hi) {
    // TODO: reject this node if it escapes (lo, hi), otherwise recurse
    // >>>
    if (root == nullptr) return true;
    if (root->val <= lo || root->val >= hi) return false;
    return allInRange(root->left, lo, hi) && allInRange(root->right, lo, hi);
    // <<<
    // STUB: return false;
}

int main() {
    TreeNode* t = buildTree({5, 1, 4, nullopt, nullopt, 3, 6});
    EXPECT_TRUE(allInRange(t, 0, 10));
    EXPECT_TRUE(allInRange(t, LLONG_MIN, LLONG_MAX));
    EXPECT_FALSE(allInRange(t, 3, 10));
    EXPECT_FALSE(allInRange(t, 0, 6));

    TreeNode* one = buildTree({5});
    EXPECT_TRUE(allInRange(one, 4, 6));
    EXPECT_FALSE(allInRange(one, 5, 6));
    EXPECT_FALSE(allInRange(one, 4, 5));

    TreeNode* big = buildTree({INT_MAX});
    EXPECT_TRUE(allInRange(big, LLONG_MIN, LLONG_MAX));

    EXPECT_TRUE(allInRange(nullptr, 0, 0));

    freeTree(t);
    freeTree(one);
    freeTree(big);
    CHECK_REPORT();
}
