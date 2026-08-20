// 108. Convert Sorted Array to Binary Search Tree
// https://leetcode.com/problems/convert-sorted-array-to-binary-search-tree/
//
// Fill in the method body, run `.\tools\run.ps1 108 solution`, then paste the
// whole `class Solution { ... };` (not the main below) into LeetCode.
//
// LeetCode accepts any height-balanced BST, but the assertions below expect the
// one you get by always taking the LOWER middle, mid = lo + (hi - lo) / 2.

#include "check.h"

class Solution {
public:
    TreeNode* sortedArrayToBST(vector<int>& nums) {
        // TODO: hand the whole array to a helper, as the closed range [0, n-1]
        // >>>
        return build(nums, 0, (int)nums.size() - 1);
        // <<<
        // STUB: return nullptr;
    }

    // Write the helper that turns ONE closed range into ONE subtree. A private
    // member function like the reference one is the simplest form; a recursive
    // lambda inside the method above also works, but then it needs an explicit
    // return type, `[&](int lo, int hi) -> TreeNode* { ... }`, because one
    // branch returns nullptr and the other a TreeNode*.
    // >>>
private:
    TreeNode* build(const vector<int>& nums, int lo, int hi) {
        if (lo > hi) return nullptr;
        int mid = lo + (hi - lo) / 2;
        TreeNode* root = new TreeNode(nums[mid]);
        root->left = build(nums, lo, mid - 1);
        root->right = build(nums, mid + 1, hi);
        return root;
    }
    // <<<
};

int main() {
    Solution s;
    vector<int> a({-10, -3, 0, 5, 9});
    TreeNode* t1 = s.sortedArrayToBST(a);
    EXPECT_EQ(treeToVector(t1),
              vector<optional<int>>({0, -10, 5, nullopt, -3, nullopt, 9}));

    vector<int> b({1, 3});
    TreeNode* t2 = s.sortedArrayToBST(b);
    EXPECT_EQ(treeToVector(t2), vector<optional<int>>({1, nullopt, 3}));

    vector<int> c({7});
    TreeNode* t3 = s.sortedArrayToBST(c);
    EXPECT_EQ(treeToVector(t3), vector<optional<int>>({7}));

    vector<int> d({1, 2, 3, 4});
    TreeNode* t4 = s.sortedArrayToBST(d);
    EXPECT_EQ(treeToVector(t4),
              vector<optional<int>>({2, 1, 3, nullopt, nullopt, nullopt, 4}));

    freeTree(t1);
    freeTree(t2);
    freeTree(t3);
    freeTree(t4);
    CHECK_REPORT();
}
