// Exercise 98-1  --  the check that looks right and is wrong
//
// The first idea everyone has: walk the tree and at each node verify that the
// left child is smaller and the right child is bigger. Write exactly that here.
// It is five lines, and it is WRONG for the problem -- the last two assertions
// below are the proof, and they are the point of this exercise.
//
//     5           node 5: left 4 < 5, right 6 > 5   ok
//    / \          node 6: left 3 < 6, right 7 > 6   ok
//   4   6         ...and yet 3 sits in the right subtree of 5 while 3 < 5,
//      / \           so this is not a search tree.
//     3   7
//
// A node's value does not only have to beat its own children. It has to beat
// every ancestor it hangs below, on the correct side of each. That is what the
// next exercise fixes.
//
// TIPS
//   root->left != nullptr && root->left->val >= root->val    left child too big
//   root->right != nullptr && root->right->val <= root->val  right child too small
//   Check both children of THIS node, then recurse into both subtrees and
//   combine with &&:  return childrenOk(root->left) && childrenOk(root->right);
//   An empty tree is fine, so the null case returns true.
//   "Strictly": equal values are NOT allowed, hence >= and <= above.

#include "check.h"

// Task: does every node beat its own two children (left smaller, right bigger)?
// Nothing more than that -- do not try to fix the flaw here.
bool childrenOk(TreeNode* root) {
    // TODO: test this node's two children, then recurse
    // >>>
    if (root == nullptr) return true;
    if (root->left != nullptr && root->left->val >= root->val) return false;
    if (root->right != nullptr && root->right->val <= root->val) return false;
    return childrenOk(root->left) && childrenOk(root->right);
    // <<<
    // STUB: return false;
}

int main() {
    TreeNode* good = buildTree({2, 1, 3});
    EXPECT_TRUE(childrenOk(good));

    TreeNode* bad = buildTree({5, 1, 4, nullopt, nullopt, 3, 6});
    EXPECT_FALSE(childrenOk(bad));

    TreeNode* dup = buildTree({2, 2, 3});
    EXPECT_FALSE(childrenOk(dup));

    TreeNode* single = buildTree({1});
    EXPECT_TRUE(childrenOk(single));

    EXPECT_TRUE(childrenOk(nullptr));

    // The trap: childrenOk says yes, the tree is still not a BST.
    TreeNode* trap = buildTree({5, 4, 6, nullopt, nullopt, 3, 7});
    EXPECT_TRUE(childrenOk(trap));

    freeTree(good);
    freeTree(bad);
    freeTree(dup);
    freeTree(single);
    freeTree(trap);
    CHECK_REPORT();
}
