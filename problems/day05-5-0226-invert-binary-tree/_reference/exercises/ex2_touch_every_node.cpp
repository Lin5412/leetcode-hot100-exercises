// Exercise 226-2  --  a recursion that walks the whole tree and hands the root back
//
// Shape of almost every "modify the tree in place" function:
//
//   TreeNode* f(TreeNode* node) {
//       if (node == nullptr) return nullptr;   // base case
//       ...do the work on node itself...
//       f(node->left);                         // fix the left subtree
//       f(node->right);                        // fix the right subtree
//       return node;                           // same pointer that came in
//   }
//
// The return value is the SAME node you were given. Nothing is rebuilt, nothing
// is copied: you edit the nodes that are already there and return the entry
// point so the caller can keep using it.
//
// TIPS
//   node->val = node->val + delta;   or   node->val += delta;
//   The recursive calls' return values can be ignored here, since the work
//   happens through the pointers. `addToAll(node->left, delta);` on its own
//   line is a perfectly normal statement.

#include "check.h"

// Task: add `delta` to the value of every node, then return the root.
//   addToAll(build([1, 2, 3]), 10) -> [11, 12, 13]
//   addToAll(nullptr, 10)          -> nullptr
TreeNode* addToAll(TreeNode* root, int delta) {
    // TODO: base case, edit this node, recurse into both children, return root
    // >>>
    if (root == nullptr) return nullptr;
    root->val += delta;
    addToAll(root->left, delta);
    addToAll(root->right, delta);
    return root;
    // <<<
    // STUB: return root;
}

int main() {
    TreeNode* small = buildTree({1, 2, 3});
    EXPECT_EQ(treeToVector(addToAll(small, 10)),
              vector<optional<int>>({11, 12, 13}));

    TreeNode* sparse = buildTree({5, 3, nullopt, 1, 4});
    EXPECT_EQ(treeToVector(addToAll(sparse, -1)),
              vector<optional<int>>({4, 2, nullopt, 0, 3}));

    TreeNode* deep = buildTree({1, 2, 3, 4, 5, 6, 7});
    EXPECT_EQ(treeToVector(addToAll(deep, 0)),
              vector<optional<int>>({1, 2, 3, 4, 5, 6, 7}));

    EXPECT_TRUE(addToAll(nullptr, 7) == nullptr);

    freeTree(small);
    freeTree(sparse);
    freeTree(deep);
    CHECK_REPORT();
}
