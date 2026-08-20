// Exercise 226-1  --  swap the two children of ONE node
//
// A TreeNode holds two pointers, `left` and `right`. Swapping them rewires the
// tree; it does not move any value around. Nothing recursive happens here, this
// exercise is only about the three lines that do the swap and the null guard.
//
// TIPS
//   node->left, node->right        the two child pointers of a node
//   swap(node->left, node->right); std::swap, works on any two same-type
//                                  lvalues. Note the semicolon.
//   The hand-written form is the same thing:
//       TreeNode* keep = node->left;
//       node->left = node->right;
//       node->right = keep;
//   if (node == nullptr) return nullptr;    the guard every tree function needs
//
// The tests below print trees in LeetCode's level order, so [2, 1, 3] is a root
// 2 with left child 1 and right child 3.

#include "check.h"

// Task: swap the left and right child of `node` itself, leave everything deeper
// untouched, and return `node`. A null node must come back as null, not crash.
//   swapChildren(build([2, 1, 3])) -> [2, 3, 1]
TreeNode* swapChildren(TreeNode* node) {
    // TODO: guard against null, then exchange the two child pointers
    // >>>
    if (node == nullptr) return nullptr;
    swap(node->left, node->right);
    return node;
    // <<<
    // STUB: return node;
}

int main() {
    TreeNode* small = buildTree({2, 1, 3});
    EXPECT_EQ(treeToVector(swapChildren(small)), vector<optional<int>>({2, 3, 1}));

    TreeNode* wide = buildTree({4, 2, 7, 1, 3, 6, 9});
    EXPECT_EQ(treeToVector(swapChildren(wide)),
              vector<optional<int>>({4, 7, 2, 6, 9, 1, 3}));

    TreeNode* lonely = buildTree({8});
    EXPECT_EQ(treeToVector(swapChildren(lonely)), vector<optional<int>>({8}));

    EXPECT_TRUE(swapChildren(nullptr) == nullptr);

    freeTree(small);
    freeTree(wide);
    freeTree(lonely);
    CHECK_REPORT();
}
