// Exercise 114-1  --  collect the NODES of a preorder walk, not their values
//
// Every traversal you have written so far copied values out of the tree. Today
// you have to rewire the tree itself, so what you need to collect is the node
// pointers. The walk is identical; only the element type of the vector changes.
//
// Preorder means: this node first, then the whole left subtree, then the whole
// right subtree.
//
// TIPS
//   vector<TreeNode*> res;        a vector of node POINTERS
//   res.push_back(node);          appends the pointer, not a copy of the node.
//                                 Writing through res[i] later changes the real
//                                 node in the tree.
//   function<void(TreeNode*)> dfs = [&](TreeNode* node) {
//       if (node == nullptr) return;
//       ...
//       dfs(node->left);
//       dfs(node->right);
//   };
//   dfs(root);
//
// valuesOf below is written for you; it exists only so the assertions can print
// something readable.

#include "check.h"

vector<int> valuesOf(const vector<TreeNode*>& nodes) {
    vector<int> res;
    for (TreeNode* node : nodes) res.push_back(node->val);
    return res;
}

// Task: every node of the tree, in preorder.
//   the tree [1, 2, 5, 3, 4, null, 6]  ->  the nodes holding 1, 2, 3, 4, 5, 6
//   an empty tree                      ->  []
vector<TreeNode*> preorderNodes(TreeNode* root) {
    // TODO: the walk above, pushing the node itself
    // >>>
    vector<TreeNode*> res;
    function<void(TreeNode*)> dfs = [&](TreeNode* node) {
        if (node == nullptr) return;
        res.push_back(node);
        dfs(node->left);
        dfs(node->right);
    };
    dfs(root);
    return res;
    // <<<
    // STUB: return {};
}

int main() {
    TreeNode* t1 = buildTree({1, 2, 5, 3, 4, nullopt, 6});
    TreeNode* t2 = buildTree({3, 9, 20, nullopt, nullopt, 15, 7});
    TreeNode* t3 = buildTree({1});
    EXPECT_EQ(valuesOf(preorderNodes(t1)), vector<int>({1, 2, 3, 4, 5, 6}));
    EXPECT_EQ(valuesOf(preorderNodes(t2)), vector<int>({3, 9, 20, 15, 7}));
    EXPECT_EQ(valuesOf(preorderNodes(t3)), vector<int>({1}));
    EXPECT_EQ(valuesOf(preorderNodes(nullptr)), vector<int>({}));
    freeTree(t1);
    freeTree(t2);
    freeTree(t3);
    CHECK_REPORT();
}
