# 108. Convert Sorted Array to Binary Search Tree

- 难度 Easy | 分组 Binary Tree | 第 5 天第 2 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/convert-sorted-array-to-binary-search-tree/

## 题意

给一个**严格递增**的数组，把它变成一棵**高度平衡**的二叉搜索树。答案不唯一，LeetCode 接受任何一棵满足条件的树。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_closed_range` | 闭区间 `[lo, hi]` 的下标算术：长度 `hi - lo + 1`、空的判据 `lo > hi`、中点 `lo + (hi - lo) / 2` |
| `ex2_mid_first_order` | 「取中点当根，再对左右两半做同样的事」这个递归本身，只输出访问顺序，不造节点 |

本题 = ex2 的递归 + 把「记录 `v[mid]`」换成「`new TreeNode(v[mid])` 并把两次递归的返回值挂上去」。

## 为什么取中点

数组已经有序，中序遍历必须还原成这个数组，所以**根左边的元素全在左子树、右边的全在右子树**是被强制的，你唯一能选的是「谁当根」。取正中间，两侧节点数最多差 1，递归下去每层都如此，树高自然是 O(log n)——这就是高度平衡。取第一个元素当根就退化成一条链。

## 操作步骤

1. 依次填 `exercises/` 下的 TODO，每个跑 `.\tools\run.ps1 108 ex1`（ex2 同理）。
2. 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 108 solution`。
3. 通过后把 `class Solution { ... };` 整块（含 `private:` 里的辅助函数）粘到 LeetCode 提交。

## 复杂度目标

每个元素造一个节点，时间 O(n)。额外空间是递归栈 O(log n)。

## 易错点

- **本题用闭区间 `[lo, hi]`，上一题（105）用的是半开区间**。闭区间的空判据是 `lo > hi`，长度是 `hi - lo + 1`。两种约定在一个文件里混用必翻车。
- 整个数组写成 `build(nums, 0, (int)nums.size() - 1)`。忘了 `- 1` 就会越界。
- `nums.size()` 是无符号的，`nums.size() - 1` 在空数组上会绕成一个天文数字。先 `(int)` 再减。
- 中点写 `lo + (hi - lo) / 2` 而不是 `(lo + hi) / 2`，后者在 lo、hi 都很大时会溢出。本题的数据溢不了，但把安全写法变成肌肉记忆。
- 辅助函数如果写成 lambda，**必须显式写返回类型**：`[&](int lo, int hi) -> TreeNode* { ... }`。因为一个分支返回 `nullptr`（类型是 `nullptr_t`）、另一个返回 `TreeNode*`，编译器推不出来会直接报错。写成 `private:` 里的成员函数就没这个问题，参考解走的是这条路。
- 本地断言钉死了「偶数长度取靠左的中点」这一种答案。你如果取靠右的中点，本地会 FAIL 但 LeetCode 照样 AC——两棵树都合法。想过本地断言就跟着参考解取 `lo + (hi - lo) / 2`。

## 卡住了

别直接翻 `_reference/`。

