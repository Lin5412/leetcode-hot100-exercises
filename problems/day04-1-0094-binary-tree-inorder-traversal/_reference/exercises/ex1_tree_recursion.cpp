// Exercise 94-1  --  a binary tree in LeetCode's C++ shape
//
// Every tree problem in this list hands you a pointer to this struct, which is
// already defined for you in check.h (LeetCode defines it in a comment at the
// top of its editor):
//
//     struct TreeNode {
//         int val;
//         TreeNode* left;
//         TreeNode* right;
//     };
//
// An absent child is a null pointer, and an empty tree is a null root. So every
// recursion over a tree has the same skeleton:
//
//     if (root == nullptr) return <the answer for an empty tree>;
//     ... combine the answers of root->left and root->right with root->val ...
//
// The null check is not optional politeness: root->val on a null pointer is a
// crash, and the recursion has nothing else to stop it.
//
// TIPS
//   root == nullptr            the empty tree / absent child test
//   root->val                  the int stored in this node
//   root->left, root->right    the two child pointers (possibly null)
//   nodeCount(root->left)      how you recurse; ordinary function call
//
//   In the tests below, buildTree({...}) turns LeetCode's level-order listing
//   into a real tree, and nullopt marks a missing node. buildTree({1, nullopt, 2})
//   is a root 1 with no left child and a right child 2. freeTree deletes it
//   again. You never write these two in a submission; they exist so the exercises
//   can be tested locally.

#include "check.h"

// Task 1: how many nodes does the tree contain?
//   nodeCount(nullptr) -> 0
//   the tree {1, 2, 3} (root 1, children 2 and 3) -> 3
int nodeCount(TreeNode* root) {
    // TODO: empty tree, otherwise 1 + the two subtrees
    // >>>
    if (root == nullptr) return 0;
    return 1 + nodeCount(root->left) + nodeCount(root->right);
    // <<<
    // STUB: return 0;
}

// Task 2: how many leaves does the tree contain? A leaf is a node with no
// children at all.
//   leafCount(nullptr) -> 0
//   the tree {1, 2, 3} -> 2      the tree {1, nullopt, 2} -> 1
int leafCount(TreeNode* root) {
    // TODO: this one needs a second base case
    // >>>
    if (root == nullptr) return 0;
    if (root->left == nullptr && root->right == nullptr) return 1;
    return leafCount(root->left) + leafCount(root->right);
    // <<<
    // STUB: return 0;
}

int main() {
    TreeNode* t1 = buildTree({1, 2, 3});
    EXPECT_EQ(nodeCount(t1), 3);
    EXPECT_EQ(leafCount(t1), 2);

    TreeNode* t2 = buildTree({1, nullopt, 2, 3});
    EXPECT_EQ(nodeCount(t2), 3);
    EXPECT_EQ(leafCount(t2), 1);

    TreeNode* t3 = buildTree({1, 2, 3, 4, 5, nullopt, 8, nullopt, nullopt, 6, 7, 9});
    EXPECT_EQ(nodeCount(t3), 9);
    EXPECT_EQ(leafCount(t3), 4);

    TreeNode* t4 = buildTree({7});
    EXPECT_EQ(nodeCount(t4), 1);
    EXPECT_EQ(leafCount(t4), 1);

    EXPECT_EQ(nodeCount(nullptr), 0);
    EXPECT_EQ(leafCount(nullptr), 0);

    freeTree(t1);
    freeTree(t2);
    freeTree(t3);
    freeTree(t4);
    CHECK_REPORT();
}
