// 437. Path Sum III
// https://leetcode.com/problems/path-sum-iii/
//
// Fill in the method body, run `.\tools\run.ps1 437 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.
//
// pathSum itself is exercise 2's outer walk; countFrom is exercise 1 and is already
// written below. Keep it as a private member and paste the whole class.

#include "check.h"

class Solution {
public:
    int pathSum(TreeNode* root, int targetSum) {
        // TODO: paths starting here, plus the same question asked of each child
        // >>>
        if (root == nullptr) return 0;
        return countFrom(root, targetSum) + pathSum(root->left, targetSum) +
               pathSum(root->right, targetSum);
        // <<<
        // STUB: return 0;
    }

private:
    int countFrom(TreeNode* node, long long remaining) {
        if (node == nullptr) return 0;
        long long rest = remaining - node->val;
        int total = (rest == 0) ? 1 : 0;
        total += countFrom(node->left, rest);
        total += countFrom(node->right, rest);
        return total;
    }
};

int main() {
    Solution s;

    TreeNode* first = buildTree({10, 5, -3, 3, 2, nullopt, 11, 3, -2, nullopt, 1});
    EXPECT_EQ(s.pathSum(first, 8), 3);

    TreeNode* second =
        buildTree({5, 4, 8, 11, nullopt, 13, 4, 7, 2, nullopt, nullopt, 5, 1});
    EXPECT_EQ(s.pathSum(second, 22), 3);

    TreeNode* chain = buildTree({1, nullopt, 2, nullopt, 3, nullopt, 4, nullopt, 5});
    EXPECT_EQ(s.pathSum(chain, 3), 2);
    EXPECT_EQ(s.pathSum(chain, 12), 1);

    TreeNode* zeros = buildTree({0, 0, 0});
    EXPECT_EQ(s.pathSum(zeros, 0), 5);

    TreeNode* empty = buildTree({});
    EXPECT_EQ(s.pathSum(empty, 1), 0);

    freeTree(first);
    freeTree(second);
    freeTree(chain);
    freeTree(zeros);
    CHECK_REPORT();
}
