// 543. Diameter of Binary Tree
// https://leetcode.com/problems/diameter-of-binary-tree/
//
// Fill in the method body, run `.\tools\run.ps1 543 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.
//
// Same single walk as exercise 2, only the recorded quantity changes: the longest
// path that bends at this node uses leftH + 1 edges going down on the left and
// rightH + 1 edges going down on the right.

#include "check.h"

class Solution {
public:
    int diameterOfBinaryTree(TreeNode* root) {
        // TODO: exercise 2's walk, recording the path that bends at each node
        // >>>
        int best = 0;
        function<int(TreeNode*)> height = [&](TreeNode* node) -> int {
            if (node == nullptr) return -1;
            int leftH = height(node->left);
            int rightH = height(node->right);
            best = max(best, leftH + rightH + 2);
            return 1 + max(leftH, rightH);
        };
        height(root);
        return best;
        // <<<
        // STUB: return -1;
    }
};

int main() {
    Solution s;

    TreeNode* wide = buildTree({1, 2, 3, 4, 5});
    EXPECT_EQ(s.diameterOfBinaryTree(wide), 3);

    TreeNode* pair2 = buildTree({1, 2});
    EXPECT_EQ(s.diameterOfBinaryTree(pair2), 1);

    TreeNode* lonely = buildTree({1});
    EXPECT_EQ(s.diameterOfBinaryTree(lonely), 0);

    TreeNode* chain = buildTree({1, 2, nullopt, 3, nullopt, 4});
    EXPECT_EQ(s.diameterOfBinaryTree(chain), 3);

    // The longest path does not touch the root: it runs 8-6-4-3-5-7-9.
    TreeNode* offCenter = buildTree({1, 2, 3, nullopt, nullopt, 4, 5, 6, nullopt,
                                     nullopt, 7, 8, nullopt, nullopt, 9});
    EXPECT_EQ(s.diameterOfBinaryTree(offCenter), 6);

    freeTree(wide);
    freeTree(pair2);
    freeTree(lonely);
    freeTree(chain);
    freeTree(offCenter);
    CHECK_REPORT();
}
