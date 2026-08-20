// 230. Kth Smallest Element in a BST
// https://leetcode.com/problems/kth-smallest-element-in-a-bst/
//
// Fill in the method body, run `.\tools\run.ps1 230 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.
//
// Collecting the whole in-order vector and returning res[k - 1] is also accepted
// and is a fine first version. The one below stops as soon as it can.

#include "check.h"

class Solution {
public:
    int kthSmallest(TreeNode* root, int k) {
        // TODO: exercise 2's counter, with the recording moved to the in-order spot
        // >>>
        int seen = 0;
        int ansValue = 0;
        function<void(TreeNode*)> dfs = [&](TreeNode* node) {
            if (node == nullptr || seen >= k) return;
            dfs(node->left);
            if (seen >= k) return;
            ++seen;
            if (seen == k) {
                ansValue = node->val;
                return;
            }
            dfs(node->right);
        };
        dfs(root);
        return ansValue;
        // <<<
        // STUB: return -1;
    }
};

int main() {
    Solution s;

    TreeNode* small = buildTree({3, 1, 4, nullopt, 2});
    EXPECT_EQ(s.kthSmallest(small, 1), 1);
    EXPECT_EQ(s.kthSmallest(small, 2), 2);
    EXPECT_EQ(s.kthSmallest(small, 4), 4);

    TreeNode* bigger = buildTree({5, 3, 6, 2, 4, nullopt, nullopt, 1});
    EXPECT_EQ(s.kthSmallest(bigger, 3), 3);
    EXPECT_EQ(s.kthSmallest(bigger, 1), 1);
    EXPECT_EQ(s.kthSmallest(bigger, 6), 6);

    TreeNode* chain = buildTree({3, 2, nullopt, 1});
    EXPECT_EQ(s.kthSmallest(chain, 2), 2);

    freeTree(small);
    freeTree(bigger);
    freeTree(chain);
    CHECK_REPORT();
}
