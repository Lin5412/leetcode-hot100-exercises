// Exercise 114-2  --  rewire a list of nodes into one right-leaning chain
//
// Given the nodes already in the order you want them, make node i point at node
// i + 1 through its RIGHT pointer, clear every left pointer, and end the chain
// with a null right pointer on the last node.
//
// This is the whole "flatten" step, separated from the walk that produced the
// order. Note that it changes the tree in place and returns nothing: the caller
// still holds the same root pointer, and the shape under it is different now.
//
// TIPS
//   nodes[i]->left = nullptr;
//   nodes[i]->right = nodes[i + 1];       for every i except the last one
//   nodes.back()->right = nullptr;        the last one ends the chain
//   for (int i = 0; i < (int)nodes.size(); ++i) { ... }
//                                         the cast keeps -Wall quiet
//   An empty vector must do nothing at all: nodes.back() on an empty vector is
//   undefined behaviour, not an error you will see.

#include "check.h"

vector<TreeNode*> preorderNodes(TreeNode* root) {
    vector<TreeNode*> res;
    function<void(TreeNode*)> dfs = [&](TreeNode* node) {
        if (node == nullptr) return;
        res.push_back(node);
        dfs(node->left);
        dfs(node->right);
    };
    dfs(root);
    return res;
}

// Task: turn the given nodes into a chain hanging to the right, in the order
// they appear in the vector.
void chainUp(const vector<TreeNode*>& nodes) {
    // TODO: clear every left, point every right at the next node
    // >>>
    for (int i = 0; i < (int)nodes.size(); ++i) {
        nodes[i]->left = nullptr;
        if (i + 1 < (int)nodes.size()) {
            nodes[i]->right = nodes[i + 1];
        } else {
            nodes[i]->right = nullptr;
        }
    }
    // <<<
    // STUB: return;
}

int main() {
    TreeNode* t1 = buildTree({1, 2, 5, 3, 4, nullopt, 6});
    chainUp(preorderNodes(t1));
    EXPECT_EQ(treeToVector(t1),
              vector<optional<int>>({1, nullopt, 2, nullopt, 3, nullopt, 4,
                                     nullopt, 5, nullopt, 6}));

    TreeNode* t2 = buildTree({1, 2});
    chainUp(preorderNodes(t2));
    EXPECT_EQ(treeToVector(t2), vector<optional<int>>({1, nullopt, 2}));

    TreeNode* t3 = buildTree({7});
    chainUp(preorderNodes(t3));
    EXPECT_EQ(treeToVector(t3), vector<optional<int>>({7}));

    chainUp(vector<TreeNode*>({}));

    freeTree(t1);
    freeTree(t2);
    freeTree(t3);
    CHECK_REPORT();
}
