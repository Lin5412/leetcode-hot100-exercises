# 230. Kth Smallest Element in a BST

- 难度 Medium | 分组 Binary Tree | 第 6 天第 1 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/kth-smallest-element-in-a-bst/

## 题意

给一棵二叉搜索树（BST）的根节点和整数 k，返回树中第 k 小的值（k 从 1 开始计）。保证 `1 <= k <= n`。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_inorder_is_sorted` | 中序遍历（左 → 本节点 → 右）在 BST 上得到的就是升序序列；顺便练「用引用参数 / 引用捕获跨递归层共享一个容器」 |
| `ex2_stop_at_kth` | 计数器 + 提前停止：`seen` 和 `ansValue` 放在递归外面按引用捕获，`if (node == nullptr \|\| seen >= k) return;` 这一行让后续递归全部空转 |

本题 = ex2 的计数骨架，把「记录节点」的位置从前序挪到中序（即两次递归调用之间）。

最省事的版本是 ex1 直接接一个下标：把整棵树中序收进 `vector<int> res`，返回 `res[k - 1]`。这也能 AC，先写这个版本跑通再改成提前停止的版本完全可以。

## 操作步骤

1. 依次填 `exercises/` 下的 TODO，每个跑 `.\tools\run.ps1 230 ex1`（ex2 同理）。
2. 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 230 solution`。
3. 通过后把 `class Solution { ... };` 粘到 LeetCode 提交。

## 复杂度目标

提前停止版：时间 O(h + k)，h 是树高——先沿最左边下降 h 层，再最多走 k 个节点。空间 O(h) 递归栈。

收集整棵树版：时间 O(n)，空间 O(n)。n ≤ 1e4，两个版本都能过。

## 易错点

- k 是 **1-indexed**。`seen == k` 时取值，不是 `seen == k - 1`，也不是 `res[k]`。
- 递归里的 `return` 只结束**当前这一层调用**，不会终止整个遍历。想真正停下来必须靠一个共享的标志（这里是 `seen >= k`）在每层入口拦截。
- 中序位置写错就变成前序或后序，结果不再有序。位置只有一个：在 `dfs(node->left)` 之后、`dfs(node->right)` 之前。
- `seen` 和 `ansValue` 必须声明在递归外并按引用捕获（`[&]`）。声明在 lambda 里面等于每层各有一份，永远数不到 k。

## 卡住了

别直接翻 `_reference/`。

