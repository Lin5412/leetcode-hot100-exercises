# 104. Maximum Depth of Binary Tree

- 难度 Easy | 分组 Binary Tree | 第 4 天第 5 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/maximum-depth-of-binary-tree/

## 题意

返回二叉树的最大深度，即从根到最远叶子的路径上的**节点个数**（不是边数）。空树是 0，单节点树是 1。

Binary Tree 组里最短的一题，两行就能写完。它的价值在于把「树上聚合递归」的固定形状钉死，后面几题全在这个形状上改动词。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_tree_recursion` | 三行骨架：空树返回中性值 → 递归左右 → 合并。用求节点数和求总和练两遍 |
| `ex2_max_over_children` | 合并方式换成 `max` 之后，「空树该返回什么」不再显然：必须是输给一切的 `INT_MIN` |

本题 = ex1 的形状 + ex2 的 `max`，中性值取 0。

## 操作步骤

1. 依次填 `exercises/` 下的 TODO，每个跑 `.\tools\run.ps1 104 ex1`（ex2 同理）。
2. 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 104 solution`。
3. 通过后把 `class Solution { ... };` 粘到 LeetCode 提交。

## 复杂度目标

每个节点访问一次，时间 O(n)。额外空间是递归栈深度 O(h)，h 是树高；最坏是退化成链的 O(n)。

## 易错点

- **别自己去判孩子是不是空**。写成 `if (root->left != nullptr) ... else ...` 会让代码翻三倍且极易漏分支。直接递归下去，让递归函数的第一行处理空树，这是三行能写完的全部原因。
- 空树返回 0 而不是 -1：题目数的是节点数，不是边数。
- `max(a, b)` 要求两个参数**类型完全相同**。`max(0, v.size())` 编译不过，因为 `size()` 是无符号的。
- 局部变量别起名叫 `max`：`using namespace std;` 已经把 `std::max` 引进来了，重名之后所有后续报错都会变得没法读。用 `best`。

## 卡住了

这题卡住的概率不高，别直接翻 `_reference/`。

