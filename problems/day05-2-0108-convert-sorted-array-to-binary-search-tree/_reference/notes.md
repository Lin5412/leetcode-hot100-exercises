# 108 参考解讲解

做完题再看。

## 整体思路

有序数组 + BST 的中序遍历有序 = 这棵树的中序遍历必须正好还原出这个数组。于是一旦选定谁当根，左右子树的元素集合就被完全钉死了：根左边的归左子树，右边的归右子树。剩下的自由度只有「选谁当根」，而要高度平衡就只能选正中间。

递归写下来是四行：

```cpp
if (lo > hi) return nullptr;
int mid = lo + (hi - lo) / 2;
TreeNode* root = new TreeNode(nums[mid]);
root->left  = build(nums, lo, mid - 1);
root->right = build(nums, mid + 1, hi);
```

## 逐段说明

```cpp
return build(nums, 0, (int)nums.size() - 1);
```
LeetCode 的签名只给了一个参数，递归需要区间，所以必须自己开一个辅助函数。这里用**闭区间**：`[0, n-1]` 表示整个数组。`(int)` 不能省，`nums.size()` 是 `size_t`，对空数组做 `size() - 1` 会绕成 `2^64 - 1`。

```cpp
if (lo > hi) return nullptr;
```
闭区间的空判据。它同时兜住了「左边没元素」「右边没元素」「整个数组为空」三种情况，所以下面不需要任何额外特判。

```cpp
int mid = lo + (hi - lo) / 2;
```
和 #35 那类二分查找里的写法完全一样。整数除法向下取整，偶数长度时取的是靠左的中点。取靠右的（`lo + (hi - lo + 1) / 2`）也能得到一棵合法的平衡 BST，只是形状不同，LeetCode 两个都收。

```cpp
root->left  = build(nums, lo, mid - 1);
root->right = build(nums, mid + 1, hi);
```
`mid` 已经被根用掉了，两侧都要跳过它，所以是 `mid - 1` 和 `mid + 1`。写成 `mid` 会让根的值重复出现，而且左半段永远不变小，直接无限递归。

## 为什么这样一定平衡

每次递归，左右两段的长度最多差 1。设 T(n) 是 n 个元素建出的树高，则 `T(n) = 1 + T(n/2)`，解出 `T(n) = O(log n)`。这也是「有序数组建平衡 BST」这个操作本身的标准做法，在别处（比如把退化的 BST 重建平衡）会再遇到。

## 辅助函数的两种写法

参考解用了 `private:` 成员函数。lambda 版本也完全可以，但有个坑：

```cpp
function<TreeNode*(int, int)> build = [&](int lo, int hi) -> TreeNode* {
```

那个 `-> TreeNode*` 不能省。一个分支 `return nullptr;`（`std::nullptr_t`）、另一个 `return root;`（`TreeNode*`），自动推导会认为两个 return 类型不一致而报错。凡是 lambda 里出现 `return nullptr;` 和返回真指针混用，就显式写返回类型。

## 复杂度

n 个元素各造一个节点、各被访问一次，时间 O(n)。递归深度 O(log n)，额外空间 O(log n)（不计返回的树本身）。

## exercise 答案要点

- ex1：`rangeLength` 要先判 `lo > hi` 返回 0，否则 `hi - lo + 1`；`middleIndex` 就是 `lo + (hi - lo) / 2`。
- ex2：`function<void(int, int)> go = [&](int lo, int hi) { if (lo > hi) return; ... };`，先 `res.push_back(v[mid])` 再递归左右。输出顺序就是原题建出的树的前序遍历，所以 ex2 绿了基本等于区间没写错。
