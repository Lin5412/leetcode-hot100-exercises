// Exercise 104-1  --  the shape of every "aggregate over a tree" recursion
//
// Almost every tree function you will write this week has the same three lines:
//
//   if (root == nullptr) return <the neutral answer for an empty tree>;
//   <combine> f(root->left), f(root->right), and root->val
//   return that
//
// The only thing that changes from problem to problem is the neutral answer and
// the way the two child answers are combined. Write both parts of this exercise
// and the shape stops being something you have to think about.
//
// TIPS
//   root == nullptr            the empty tree; ALWAYS the first line
//   root->val                  the value stored in this node
//   root->left, root->right    the two children, each a TreeNode* that may be null
//   Do NOT test the children for null yourself. Just recurse into them and let
//   the first line of the recursive call handle it. That is what makes the code
//   three lines instead of ten.

#include "check.h"

// Task 1: how many nodes does the tree hold?
//   the tree [3, 9, 20, null, null, 15, 7]  ->  5
//   an empty tree                           ->  0
int totalNodes(TreeNode* root) {
    // TODO: neutral answer 0, combine with +
    // >>>
    if (root == nullptr) return 0;
    return 1 + totalNodes(root->left) + totalNodes(root->right);
    // <<<
    // STUB: return -1;
}

// Task 2: the sum of every value in the tree.
//   the tree [3, 9, 20, null, null, 15, 7]  ->  54
//   an empty tree                           ->  0
int sumValues(TreeNode* root) {
    // TODO: same shape, one word changed
    // >>>
    if (root == nullptr) return 0;
    return root->val + sumValues(root->left) + sumValues(root->right);
    // <<<
    // STUB: return -1;
}

int main() {
    TreeNode* t1 = buildTree({3, 9, 20, nullopt, nullopt, 15, 7});
    TreeNode* t2 = buildTree({1, nullopt, 2});
    EXPECT_EQ(totalNodes(t1), 5);
    EXPECT_EQ(totalNodes(t2), 2);
    EXPECT_EQ(totalNodes(nullptr), 0);
    EXPECT_EQ(sumValues(t1), 54);
    EXPECT_EQ(sumValues(t2), 3);
    EXPECT_EQ(sumValues(nullptr), 0);
    freeTree(t1);
    freeTree(t2);
    CHECK_REPORT();
}
