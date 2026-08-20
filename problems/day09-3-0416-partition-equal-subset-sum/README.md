# 416. Partition Equal Subset Sum

- 难度 Medium | 分组 Dynamic Programming（0/1 背包） | 第 9 天第 3 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/partition-equal-subset-sum/

## 题意

给整数数组 `nums`（长度 ≤ 200，每个元素 1..100），问能不能把它分成两组，使两组的和相等。能返回 `true`，不能返回 `false`。

## 先把题目翻译成背包

「分成两组且和相等」听着像分组问题，其实不是。两组相等 ⇒ 每组都等于 `total / 2`。所以你要找的只是**一个和恰好等于 total/2 的子集**，剩下的元素自动构成另一组。于是：

- `total` 是奇数 → 直接 `false`；
- `total` 是偶数 → 问题变成「能否从 nums 里挑若干个数，和恰好为 target = total/2」。

这就是标准的 **0/1 背包**：每个数只有「选」和「不选」两种状态，重量和价值是同一个数。本题新增的知识点只有一个 —— 0/1 背包的一维写法为什么必须**倒着循环**。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_half_target` | 化归：求总和、奇数直接否、返回 target |
| `ex2_one_item_row` | **状态与转移**：`reach[j]` 表示「已考虑的物品能否凑出和 j」，一件物品由上一行推出新一行 |
| `ex3_reverse_inplace` | **一维滚动**：只留一行、原地更新，以及 `j` 为什么必须从大到小 |

本题 = ex1 求出 target + 对每个数做一次 ex3 的更新 + 最后看 `can[target]`。

## 和 #322 对照着记

两题的三行核心几乎一样，差别只在内层循环方向：

| | 内层 j 方向 | 含义 |
|---|---|---|
| #322 零钱兑换 | 从小到大 | 同一枚硬币可以用无限次（完全背包） |
| #416 本题 | 从大到小 | 每个数只能用一次（0/1 背包） |

原因在 `ex3` 的 TIPS 里写清楚了：`can[j]` 要读的是「这件物品出现之前」的 `can[j - x]`，倒着走时小下标还没被本轮改过。

## 操作步骤

1. 依次填 `exercises/` 下的 TODO，每个跑 `.\tools\run.ps1 416 ex1`（ex2、ex3 同理）。
2. 三个全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 416 solution`。
3. 通过后把 `class Solution { ... };` 粘到 LeetCode 提交。

## 复杂度目标

设 n = nums.size()，target = total/2 ≤ 200 × 100 / 2 = 10000。时间 O(n · target) ≤ 2×10^6，空间 O(target)。用二维表 `vector<vector<bool>>` 也能过（2×10^6 个 bool），但一维是标准写法。

## 易错点

- 总和为奇数的特判不能忘，否则 `target` 被整除截断，答案会错。
- `vector<bool> can(target + 1, false);` 长度是 **target + 1**，因为下标要取到 target。
- `can[0] = true;` 必须写：空集能凑出 0，这是整个递推的起点。漏了这一句全表恒为 false。
- 内层循环的下界是 `j >= x`，且 `j` 要声明成 `int`。写成 `size_t` 时 `j >= x` 永远成立，循环不会结束。
- 局部变量避开 `count` / `max` / `min` / `size` / `data` / `find` 这些 std 里的常见名字；参考解用的是 `total` / `target` / `can`。

## 卡住了

DP 卡住时先回答：状态那句话是什么？这一格从哪一格来？填表顺序为什么合法？答不上来的那条就是卡点。

