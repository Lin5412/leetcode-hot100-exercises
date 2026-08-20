// 124. Binary Tree Maximum Path Sum
// https://leetcode.com/problems/binary-tree-maximum-path-sum/
//
// Fill in the two bodies, run `.\tools\run.ps1 124 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode. The
// private helper goes with it.
//
// gain() is exercise 2's maxDownward with one extra line in the middle: before
// returning, it updates best with exercise 1's pathThroughTop for this node --
// the pattern of exercise 3.

#include "check.h"

class Solution {
public:
    int maxPathSum(TreeNode* root) {
        // TODO: start the running answer at INT_MIN, run the walk, return it
        // >>>
        int best = INT_MIN;
        gain(root, best);
        return best;
        // <<<
        // STUB: return 0;
    }

private:
    // Returns what `node` can hand up to its parent; records into `best` the
    // value of the best path whose highest point is `node`.
    int gain(TreeNode* node, int& best) {
        // TODO: clamp both children at 0, update best with both, return with one
        // >>>
        if (node == nullptr) return 0;
        int leftGain = max(0, gain(node->left, best));
        int rightGain = max(0, gain(node->right, best));
        best = max(best, node->val + leftGain + rightGain);
        return node->val + max(leftGain, rightGain);
        // <<<
        // STUB: return 0;
    }
};

int main() {
    Solution s;
    TreeNode* t1 = buildTree({1, 2, 3});
    EXPECT_EQ(s.maxPathSum(t1), 6);

    TreeNode* t2 = buildTree({-10, 9, 20, nullopt, nullopt, 15, 7});
    EXPECT_EQ(s.maxPathSum(t2), 42);

    TreeNode* t3 = buildTree({-3});
    EXPECT_EQ(s.maxPathSum(t3), -3);

    // Every value negative: the answer is the least bad single node.
    TreeNode* t4 = buildTree({-2, -1});
    EXPECT_EQ(s.maxPathSum(t4), -1);

    TreeNode* t5 = buildTree({2, -1});
    EXPECT_EQ(s.maxPathSum(t5), 2);

    TreeNode* t6 = buildTree({5, 4, 8, 11, nullopt, 13, 4,
                              7, 2, nullopt, nullopt, nullopt, 1});
    EXPECT_EQ(s.maxPathSum(t6), 48);

    TreeNode* t7 = buildTree({-1, -2, -3});
    EXPECT_EQ(s.maxPathSum(t7), -1);

    freeTree(t1);
    freeTree(t2);
    freeTree(t3);
    freeTree(t4);
    freeTree(t5);
    freeTree(t6);
    freeTree(t7);
    CHECK_REPORT();
}
