// 114. Flatten Binary Tree to Linked List
// https://leetcode.com/problems/flatten-binary-tree-to-linked-list/
//
// Fill in the method body, run `.\tools\run.ps1 114 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.
//
// The method returns void: you rewire the tree the caller already owns. Do not
// build a new tree and do not reassign the local `root`, that changes nothing
// the caller can see.

#include "check.h"

class Solution {
public:
    void flatten(TreeNode* root) {
        // TODO: exercise 1 collects the order, exercise 2 rewires it
        // >>>
        vector<TreeNode*> nodes;
        function<void(TreeNode*)> dfs = [&](TreeNode* node) {
            if (node == nullptr) return;
            nodes.push_back(node);
            dfs(node->left);
            dfs(node->right);
        };
        dfs(root);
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
};

int main() {
    Solution s;
    TreeNode* t1 = buildTree({1, 2, 5, 3, 4, nullopt, 6});
    s.flatten(t1);
    EXPECT_EQ(treeToVector(t1),
              vector<optional<int>>({1, nullopt, 2, nullopt, 3, nullopt, 4,
                                     nullopt, 5, nullopt, 6}));

    TreeNode* t2 = buildTree({0});
    s.flatten(t2);
    EXPECT_EQ(treeToVector(t2), vector<optional<int>>({0}));

    TreeNode* t3 = buildTree({1, 2});
    s.flatten(t3);
    EXPECT_EQ(treeToVector(t3), vector<optional<int>>({1, nullopt, 2}));

    TreeNode* t4 = buildTree({3, 9, 20, nullopt, nullopt, 15, 7});
    s.flatten(t4);
    EXPECT_EQ(treeToVector(t4),
              vector<optional<int>>({3, nullopt, 9, nullopt, 20, nullopt, 15,
                                     nullopt, 7}));

    s.flatten(nullptr);

    freeTree(t1);
    freeTree(t2);
    freeTree(t3);
    freeTree(t4);
    CHECK_REPORT();
}
