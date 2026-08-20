# 437. Path Sum III

- 难度 Medium | 分组 Binary Tree | 第 6 天第 3 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/path-sum-iii/

## 题意

给一棵二叉树和整数 `targetSum`，统计有多少条**向下的**路径，其节点值之和等于 `targetSum`。路径不必从根开始、也不必到叶子结束，但方向必须始终是父 → 子（不能拐弯往上走）。节点数 ≤ 1000，节点值范围 ±1e9。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_paths_from_one_node` | 固定起点的计数递归：带着「还差多少」往下走，`rest == 0` 就记一条；以及为什么中间量必须用 `long long` |
| `ex2_run_it_at_every_node` | 两层递归叠起来：外层走遍每个节点，内层对该节点做一次 ex1。两个递归写成两个函数，别揉在一起 |

本题 = ex2 的外层走法，把内层的 `subtreeSize` 换成 ex1 的 `countFrom`。

## 操作步骤

1. 依次填 `exercises/` 下的 TODO，跑 `.\tools\run.ps1 437 ex1`（ex2 同理）。
2. 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 437 solution`。`countFrom` 已经作为 `private` 成员写在文件里了，你只写 `pathSum`。
3. 通过后把 `class Solution { ... };` 整块（含 `private:` 部分）粘到 LeetCode 提交。

## 复杂度目标

时间 O(n·h)：外层 n 个节点，每个节点内层扫自己的子树；链状树退化成 O(n²)。n ≤ 1000，稳过。空间 O(h) 递归栈。

存在 O(n) 的前缀和 + 哈希表解法，等 #560 打完底子再回头看更划算，这里不要求。

## 易错点

- **必须用 `long long`**。路径上可以有 1000 个 1e9，累加或者累减都会冲出 `int`。参考文件里的 `countFrom` 第二个参数已经是 `long long`，你自己写的中间变量也要跟着用 `long long`，写成 `int rest = ...` 就前功尽弃。
- 数到 `rest == 0` 之后**不能停**。节点值可以是负数，继续往下可能再次凑够，那是另一条路径。
- 左右子树的结果是**相加**，不是取其一，也不是取较大值。
- 两层递归别写混：外层的 `pathSum` 每层只负责「本节点起的条数 + 左子树的总数 + 右子树的总数」，它自己不做减法。

## 卡住了

先确认自己能说清「外层在数什么、内层在数什么」，说不清就是没分开。

