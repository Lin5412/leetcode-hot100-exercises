# 124. Binary Tree Maximum Path Sum

- 难度 **Hard** | 分组 Binary Search | 第 3 天第 4 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/binary-tree-maximum-path-sum/

## 题意

树上的一条「路径」是一串首尾相接的节点（相邻两个之间有边），每个节点最多出现一次，路径不必经过根。求所有非空路径中节点值之和的最大值。节点值可以是负数。

分组写着 Binary Search 是官方题单的分组噪声，这题和二分毫无关系，它是树形递归。**它是 Binary Search 组里最难的一题**：如果直接开始觉得没头绪，先去做 #94、#98、#101 三道树题把 `TreeNode` 的手感练出来，再回来。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_node_arithmetic` | 一个节点要算的两个不同的数：交给父亲的（只能选一边）、以自己为最高点的（可以两边都要）。以及 `max(0, x)` 丢掉负分支 |
| `ex2_max_downward` | 「从本节点出发一路向下」的最大和，在真的树上递归算出来。这就是要交给父亲的那个数 |
| `ex3_track_while_returning` | 递归返回一个量、同时用外部变量记录另一个量的写法，以及为什么起点必须是 `INT_MIN` 而不是 0 |

本题 = ex2 的递归，在返回之前插一行 ex3 式的 `best = max(best, ...)`，里面填 ex1 的第二个式子。

## 关键：一次递归，两个量

这是本题唯一的难点，想通就没别的了。设 `gain(node)` = 从 node 出发、只往下走、能拿到的最大和。递归到 node 时：

- **要交给父亲的**：`node->val + max(leftGain, rightGain)`。路径若还要往上延伸到父亲，就只能从一个孩子上来，不能两边都走 —— 否则它在 node 处就分叉了，不是一条路径。
- **要记录进答案的**：`node->val + leftGain + rightGain`。以 node 为最高点的路径可以左边下去、上来、右边下去，但这样的路径不可能再往上延伸，所以它只参与更新全局答案，不作为返回值。

两个孩子的贡献都先 `max(0, ...)` 夹一下：某边总和为负就干脆不要那边。

## 操作步骤

1. 依次填 `exercises/` 下的 TODO，每个跑一次：`.\tools\run.ps1 124 ex1`（ex2、ex3 同理）。
2. 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 124 solution`。
3. 通过后把 `class Solution { ... };` 粘到 LeetCode 提交（`private:` 里的辅助函数一起带上）。

## 复杂度目标

每个节点访问一次，时间 O(n)，额外空间 O(h)（递归栈，h 是树高，最坏 O(n)）。

## 易错点

- **全局答案的初值必须是 `INT_MIN`，不能是 0**。节点值可以全为负，此时答案是负数；从 0 起步会错误地把答案抬到 0。
- 返回值里是 `max(leftGain, rightGain)`（选一边），更新答案时是 `leftGain + rightGain`（两边）。这两处写反是本题最常见的错。
- 辅助函数带 `int& best` 参数时，形参必须是引用，否则每层改的是自己的副本，最后 `best` 还是 `INT_MIN`。
- 空指针返回 0，别忘了这个基准情形，否则 `node->val` 会解引用空指针直接崩。

## 卡住了

这题卡住是正常的，不要硬耗超过二十分钟。

