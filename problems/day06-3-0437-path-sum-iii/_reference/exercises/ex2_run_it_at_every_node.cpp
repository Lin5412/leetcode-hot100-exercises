// Exercise 437-2  --  a recursion whose body calls another recursion
//
// Exercise 1 answers a question about ONE starting node. The real problem wants
// that answer for EVERY node, added up. The outer walk is itself a recursion:
//
//   totalOver(node):
//       node == nullptr -> 0
//       return f(node) + totalOver(node->left) + totalOver(node->right)
//
// Two recursions stacked, not one recursion doing two jobs. Keep them in
// separate functions; mixing them into one is the classic way to get lost here.
//
// The cost: the outer walk visits n nodes and each call runs an O(subtree)
// inner walk, so the whole thing is O(n * h) and O(n^2) on a degenerate chain.
// With n <= 1000 that is fine, and it is what most accepted solutions do.
//
// TIPS
//   `subtreeSize` below is already written for you; treat it as exercise 1's
//   countFrom. You only write the outer walk.
//   int total = subtreeSize(root);
//   total += totalOfAllSubtreeSizes(root->left);

#include "check.h"

int subtreeSize(TreeNode* node) {
    if (node == nullptr) return 0;
    return 1 + subtreeSize(node->left) + subtreeSize(node->right);
}

// Task: add up subtreeSize(node) over every node of the tree.
//   Tree [1, 2, 3]: sizes are 3, 1, 1 -> 5
//   A chain of three nodes: sizes are 3, 2, 1 -> 6
int totalOfAllSubtreeSizes(TreeNode* root) {
    // TODO: this node's answer, plus the same total for each child
    // >>>
    if (root == nullptr) return 0;
    return subtreeSize(root) + totalOfAllSubtreeSizes(root->left) +
           totalOfAllSubtreeSizes(root->right);
    // <<<
    // STUB: return 0;
}

int main() {
    TreeNode* small = buildTree({1, 2, 3});
    EXPECT_EQ(totalOfAllSubtreeSizes(small), 5);

    TreeNode* chain = buildTree({1, 2, nullopt, 3});
    EXPECT_EQ(totalOfAllSubtreeSizes(chain), 6);

    TreeNode* lonely = buildTree({4});
    EXPECT_EQ(totalOfAllSubtreeSizes(lonely), 1);

    TreeNode* full = buildTree({1, 2, 3, 4, 5, 6, 7});
    EXPECT_EQ(totalOfAllSubtreeSizes(full), 17);

    EXPECT_EQ(totalOfAllSubtreeSizes(nullptr), 0);

    freeTree(small);
    freeTree(chain);
    freeTree(lonely);
    freeTree(full);
    CHECK_REPORT();
}
