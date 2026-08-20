// Exercise 230-1  --  in-order traversal of a BST comes out sorted
//
// In-order means: left subtree first, then this node, then right subtree.
//
//   visit(node):
//       if node == nullptr: return
//       visit(node->left)
//       record node->val          <-- the "in" position, between the two calls
//       visit(node->right)
//
// In a BST every value on the left is smaller than the node and every value on
// the right is larger, so that recording order is exactly the sorted order.
// This one sentence is the whole reason problem 230 is easy.
//
// TIPS -- how to accumulate into one vector across all recursion levels.
//   Pass the output container BY REFERENCE, so every level appends to the same
//   object instead of to its own copy:
//       void visit(TreeNode* node, vector<int>& out) { ... out.push_back(...); }
//   The outer function owns it and returns it:
//       vector<int> res;
//       visit(root, res);
//       return res;
//   A `vector<int>&` parameter cannot bind to a temporary, so you must call it
//   with a named variable like `res`.
//   The lambda form of the same thing captures the vector instead of taking it
//   as a parameter:
//       function<void(TreeNode*)> visit = [&](TreeNode* node) { ... };

#include "check.h"

// Task: return every value of the tree in in-order.
//   inorderValues(build([3, 1, 4, nullopt, 2])) -> [1, 2, 3, 4]
//   inorderValues(nullptr)                      -> []
vector<int> inorderValues(TreeNode* root) {
    // TODO: walk left, record, walk right
    // >>>
    vector<int> res;
    function<void(TreeNode*)> visit = [&](TreeNode* node) {
        if (node == nullptr) return;
        visit(node->left);
        res.push_back(node->val);
        visit(node->right);
    };
    visit(root);
    return res;
    // <<<
    // STUB: return {};
}

int main() {
    TreeNode* bst = buildTree({3, 1, 4, nullopt, 2});
    EXPECT_EQ(inorderValues(bst), vector<int>({1, 2, 3, 4}));

    TreeNode* bigger = buildTree({5, 3, 6, 2, 4, nullopt, nullopt, 1});
    EXPECT_EQ(inorderValues(bigger), vector<int>({1, 2, 3, 4, 5, 6}));

    TreeNode* lonely = buildTree({7});
    EXPECT_EQ(inorderValues(lonely), vector<int>({7}));

    EXPECT_EQ(inorderValues(nullptr), vector<int>({}));

    // Not a BST: in-order still visits left, node, right, it just is not sorted.
    TreeNode* plain = buildTree({1, 2, 3});
    EXPECT_EQ(inorderValues(plain), vector<int>({2, 1, 3}));

    freeTree(bst);
    freeTree(bigger);
    freeTree(lonely);
    freeTree(plain);
    CHECK_REPORT();
}
