// Exercise 101-1  --  a recursion that walks two trees at once
//
// Every tree recursion so far took one node pointer. This one takes two and
// steps them forward together. The base cases are the only fiddly part, and
// there are exactly three of them, in this order:
//
//     both null            -> true    (two empty subtrees match)
//     exactly one null     -> false   (shapes differ)
//     both non-null        -> compare the values, then recurse
//
// Get the order wrong and you dereference a null pointer: the "exactly one is
// null" test must come before you touch a->val.
//
// TIPS
//   bool sameTree(TreeNode* a, TreeNode* b)        two parameters, not one
//   if (a == nullptr && b == nullptr) return true;
//   if (a == nullptr || b == nullptr) return false;   && then ||, in that order
//   if (a->val != b->val) return false;
//   return sameTree(a->left, b->left) && sameTree(a->right, b->right);
//
//   `&&` short-circuits: if the left call returns false the right one is never
//   made, which is exactly what you want.

#include "check.h"

// Task: are the two trees identical in both shape and values?
bool sameTree(TreeNode* a, TreeNode* b) {
    // TODO: three base cases, then recurse on the two children pairwise
    // >>>
    if (a == nullptr && b == nullptr) return true;
    if (a == nullptr || b == nullptr) return false;
    if (a->val != b->val) return false;
    return sameTree(a->left, b->left) && sameTree(a->right, b->right);
    // <<<
    // STUB: return false;
}

int main() {
    TreeNode* a1 = buildTree({1, 2, 3});
    TreeNode* a2 = buildTree({1, 2, 3});
    EXPECT_TRUE(sameTree(a1, a2));

    TreeNode* b1 = buildTree({1, 2, 3});
    TreeNode* b2 = buildTree({1, 3, 2});
    EXPECT_FALSE(sameTree(b1, b2));

    // Same values, different shape: 2 hangs on the left in one, on the right
    // in the other.
    TreeNode* c1 = buildTree({1, 2});
    TreeNode* c2 = buildTree({1, nullopt, 2});
    EXPECT_FALSE(sameTree(c1, c2));

    TreeNode* d1 = buildTree({1, 2, 2, 3, 4, 4, 3});
    TreeNode* d2 = buildTree({1, 2, 2, 3, 4, 4, 3});
    EXPECT_TRUE(sameTree(d1, d2));

    TreeNode* e1 = buildTree({5});
    EXPECT_FALSE(sameTree(e1, nullptr));
    EXPECT_FALSE(sameTree(nullptr, e1));
    EXPECT_TRUE(sameTree(nullptr, nullptr));

    freeTree(a1);
    freeTree(a2);
    freeTree(b1);
    freeTree(b2);
    freeTree(c1);
    freeTree(c2);
    freeTree(d1);
    freeTree(d2);
    freeTree(e1);
    CHECK_REPORT();
}
