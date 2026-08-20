// Exercise 236-1  --  does this subtree contain that exact node?
//
// The problem hands you POINTERS to two nodes, not values. So "is p somewhere
// below me" is a question about pointer identity: `node == target`, comparing
// the two addresses. Comparing `node->val == target->val` would be a different
// question, and in this exercise the tests are built so that it gives the wrong
// answer.
//
// TIPS
//   if (root == nullptr) return false;    an empty subtree contains nothing
//   if (root == target) return true;      identity, one node compared to one node
//   `a || b` evaluates b only when a is false, so writing the two recursive
//   calls joined by || already gives you the "stop as soon as found" behaviour.
//
// A node counts as its own descendant here: contains(p, p) is true. That
// convention is what makes example 2 of the real problem work.

#include "check.h"

// Task: is `target` the node `root` itself, or any node below it?
bool contains(TreeNode* root, TreeNode* target) {
    // TODO: two base cases, then ask both children
    // >>>
    if (root == nullptr) return false;
    if (root == target) return true;
    return contains(root->left, target) || contains(root->right, target);
    // <<<
    // STUB: return false;
}

int main() {
    TreeNode* root = buildTree({3, 5, 1, 6, 2, 0, 8});
    TreeNode* five = root->left;
    TreeNode* one = root->right;
    TreeNode* zero = one->left;
    TreeNode* six = five->left;

    EXPECT_TRUE(contains(root, five));
    EXPECT_TRUE(contains(root, zero));
    EXPECT_TRUE(contains(five, five));
    EXPECT_TRUE(contains(five, six));
    EXPECT_FALSE(contains(five, zero));
    EXPECT_FALSE(contains(one, six));
    EXPECT_FALSE(contains(nullptr, six));

    // Same value, different node: identity says no.
    TreeNode* stranger = new TreeNode(5);
    EXPECT_FALSE(contains(root, stranger));

    delete stranger;
    freeTree(root);
    CHECK_REPORT();
}
