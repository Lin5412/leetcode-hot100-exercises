// Exercise 94-2  --  collecting values into one shared vector
//
// A traversal has to append to a single vector across all recursion levels, so
// the vector cannot be a plain return value of the recursion. Two ways to share
// it, both standard:
//
// (a) a helper that takes the vector by reference:
//       void walk(TreeNode* node, vector<int>& out) {
//           if (node == nullptr) return;
//           out.push_back(node->val);
//           walk(node->left, out);
//           walk(node->right, out);
//       }
//     and the public function does:  vector<int> res; walk(root, res); return res;
//     The & is what makes every level append to the same object. Without it
//     each call would push into its own copy and you would get [] back.
//
// (b) the recursive lambda from day 1:
//       function<void(TreeNode*)> walk = [&](TreeNode* node) { ... };
//       walk(root);
//     `[&]` captures res by reference, same effect, no extra parameter.
//
// Preorder means: this node first, then the whole left subtree, then the whole
// right subtree. Moving the push_back line to the middle or to the end gives
// inorder or postorder -- the three orders differ by nothing else.
//
// TIPS
//   vector<int> res;               the accumulator
//   res.push_back(node->val);      append one value
//   walk(node->left, res);         recurse; note res is passed on, not copied
//   Declaring the helper ABOVE the function that calls it is required in C++.

#include "check.h"

// Task: return the values of the tree in preorder (node, left, right).
//   the tree {1, nullopt, 2, 3}  -> [1, 2, 3]
//   the tree {1, 2, 3}           -> [1, 2, 3]
//   nullptr                      -> []
vector<int> preorder(TreeNode* root) {
    // TODO: walk the tree, appending into one vector
    // >>>
    vector<int> res;
    function<void(TreeNode*)> walk = [&](TreeNode* node) {
        if (node == nullptr) return;
        res.push_back(node->val);
        walk(node->left);
        walk(node->right);
    };
    walk(root);
    return res;
    // <<<
    // STUB: return {};
}

int main() {
    TreeNode* t1 = buildTree({1, 2, 3});
    EXPECT_EQ(preorder(t1), vector<int>({1, 2, 3}));

    TreeNode* t2 = buildTree({1, nullopt, 2, 3});
    EXPECT_EQ(preorder(t2), vector<int>({1, 2, 3}));

    TreeNode* t3 = buildTree({1, 2, 3, 4, 5, nullopt, 8, nullopt, nullopt, 6, 7, 9});
    EXPECT_EQ(preorder(t3), vector<int>({1, 2, 4, 5, 6, 7, 3, 8, 9}));

    TreeNode* t4 = buildTree({-1});
    EXPECT_EQ(preorder(t4), vector<int>({-1}));

    EXPECT_EQ(preorder(nullptr), vector<int>({}));

    freeTree(t1);
    freeTree(t2);
    freeTree(t3);
    freeTree(t4);
    CHECK_REPORT();
}
