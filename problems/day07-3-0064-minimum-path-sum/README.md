# 64. Minimum Path Sum

- 难度 Medium | 分组 Dynamic Programming | 第 7 天第 3 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/minimum-path-sum/

## 题意

m × n 网格里每格有一个非负数，从左上角走到右下角，每步只能向右或向下，求经过的数字之和最小是多少。m, n ≤ 200，格子值 ≤ 200。

紧接 #62 做。**骨架和 #62 一模一样**，只改两处：边界不再是常数 1 而是前缀和，转移不再是相加而是取 min。要记住的就是这组对照。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_row_prefix` | **边界**：一行的前缀和 `out[k] = out[k-1] + v[k]`。第 0 行、第 0 列的 dp 值就是它 |
| `ex2_cell_from_neighbours` | **转移**：`value + min(up, left)`，缺失的前驱（用 -1 表示）要先挡掉再比较 |
| `ex3_walk_back_the_path` | **从填好的表里倒推路径**：从右下角往回走，每步选表值更小的那个前驱，最后 `reverse` |

本题 = ex1 的两条边界 + ex2 的规则 + #62 的双重循环。ex3 不参与拼装，它练的是「DP 表能回答的不止那个数」——面试常见追问。

## 计数 vs 最优化

- #62 问「有多少条路」→ 两个前驱**相加**。
- #64 问「最好的路多少钱」→ 两个前驱**取 min**，再加上本格代价。

这是同一个模板的两种目标函数。看到「有多少种」就求和，看到「最小/最大/最长」就取极值。

## 操作步骤

1. 按 ex1 → ex3 的顺序填 `exercises/`，每个跑 `.\tools\run.ps1 64 ex1`（ex2、ex3 同理）。
2. 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 64 solution`。
3. 通过后把 `class Solution { ... };` 粘到 LeetCode 提交。

## 复杂度目标

时间 O(m·n)，空间 O(m·n)；用一维滚动数组或直接改写 `grid` 可以做到 O(n) / O(1) 额外空间。m·n ≤ 4e4，怎么写都过。

## 易错点

- 边界不能只写 `dp[0][j] = grid[0][j]`，那是把前面的代价漏掉了；必须累加。
- 取 min 之前一定要先处理「前驱不存在」。把不存在当成 0 会让最优解白嫖一条不存在的路；当成一个很大的数也行，但别用 `INT_MAX` 再加东西（溢出）。exercise 2 用 -1 当哨兵就是为了逼你显式判断。
- 函数签名是 `int minPathSum(vector<vector<int>>& grid)`，**非 const 引用**。本地测试必须先建具名变量再传，`s.minPathSum({{1,2}})` 编译不过（临时对象不能绑非 const 左值引用）——这个坑在 #17 一组里踩过一次了。
- `EXPECT_EQ` 里带逗号的构造要先赋给具名变量，宏会按逗号拆参数。
- `reverse(path.begin(), path.end());` 是原地修改、返回 void，不能写 `path = reverse(...)`。

## 卡住了

先自己撑十分钟。还不行就回到对应 exercise 的 TIPS 重读一遍，需要的语法和思路都写在那里。仍然没有头绪，再去看 `_reference/`。

