# 108. Convert Sorted Array to Binary Search Tree

- Difficulty: Easy
- Group: Binary Tree
- Link: https://leetcode.com/problems/convert-sorted-array-to-binary-search-tree/
- Tags: array, divide-and-conquer, tree, binary-search-tree, binary-tree

## Statement

Given an integer array `nums` where the elements are sorted in **ascending order**, convert *it to a height-balanced*** *binary search tree*.

 

**Example 1:**

```
Input: nums = [-10,-3,0,5,9]
Output: [0,-3,9,-10,null,5]
Explanation: [0,-10,5,null,-3,null,9] is also accepted:
```

**Example 2:**

```
Input: nums = [1,3]
Output: [3,1]
Explanation: [1,null,3] and [3,1] are both height-balanced BSTs.
```

 

**Constraints:**

- `1 <= nums.length <= 10^4`

- `-10^4 <= nums[i] <= 10^4`

- `nums` is sorted in a **strictly increasing** order.

## Example testcases (raw)

```
[-10,-3,0,5,9]
[1,3]
```

## LeetCode C++ signature

```cpp
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    TreeNode* sortedArrayToBST(vector<int>& nums) {
        
    }
};
```
