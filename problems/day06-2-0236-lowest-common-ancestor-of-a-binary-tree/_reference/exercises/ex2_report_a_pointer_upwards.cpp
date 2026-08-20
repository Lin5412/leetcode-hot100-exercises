// Exercise 236-2  --  a search that reports a POINTER back up the recursion
//
// Exercise 1 returned bool. Returning the node instead costs nothing and carries
// strictly more information, and that extra information is what problem 236
// lives on.
//
//   TreeNode* f(TreeNode* node) {
//       if (node == nullptr) return nullptr;       // nothing here
//       if (<node itself qualifies>) return node;  // found, stop descending
//       TreeNode* fromLeft = f(node->left);
//       if (fromLeft != nullptr) return fromLeft;  // pass the hit upwards
//       return f(node->right);
//   }
//
// Read the last three lines as a rule: each node asks its children and forwards
// whatever came back. `nullptr` means "my whole subtree has nothing".
//
// TIPS
//   TreeNode* fromLeft = f(node->left);      declare the type, do not use auto
//                                            here if you are unsure what it is
//   if (fromLeft != nullptr) return fromLeft;
//   Comparing with `nullptr` and using the pointer as a condition (`if (fromLeft)`)
//   mean the same thing; the explicit form is easier to read back.

#include "check.h"

// Task: return a pointer to the first node, in pre-order, whose value is `a` or
// `b`. Return nullptr when the subtree holds neither.
TreeNode* findEither(TreeNode* root, int a, int b) {
    // TODO: check this node, then the left subtree, then the right subtree
    // >>>
    if (root == nullptr) return nullptr;
    if (root->val == a || root->val == b) return root;
    TreeNode* fromLeft = findEither(root->left, a, b);
    if (fromLeft != nullptr) return fromLeft;
    return findEither(root->right, a, b);
    // <<<
    // STUB: return nullptr;
}

int main() {
    TreeNode* root = buildTree({3, 5, 1, 6, 2, 0, 8});
    TreeNode* five = root->left;
    TreeNode* one = root->right;
    TreeNode* six = five->left;
    TreeNode* eight = one->right;

    EXPECT_EQ(findEither(root, 5, 1), five);
    EXPECT_EQ(findEither(root, 8, 6), six);
    EXPECT_EQ(findEither(root, 3, 8), root);
    EXPECT_EQ(findEither(one, 8, 6), eight);
    EXPECT_EQ(findEither(five, 5, 5), five);
    EXPECT_TRUE(findEither(root, 100, 200) == nullptr);
    EXPECT_TRUE(findEither(nullptr, 3, 5) == nullptr);

    freeTree(root);
    CHECK_REPORT();
}
