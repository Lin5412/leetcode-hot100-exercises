# 53. Maximum Subarray

- 难度 Medium | 分组 Misc | 第 19 天第 3 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/maximum-subarray/

## 题意

给一个整数数组，找出和最大的**连续子数组**，返回它的和。数组非空，元素可以是负数。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_best_ending_here` | DP 状态定义：`best[i]` = 以下标 i **结尾**的子数组的最大和，递推 `best[i] = max(best[i-1] + nums[i], nums[i])` |
| `ex2_max_of_vector` | 取一个 vector 的最大值，以及「初值必须用 `v[0]` 而不是 0」这个必踩的坑 |

本题 = ex1 建表 + ex2 取最大值。写出来之后再想想：`best[i]` 只用到 `best[i-1]`，所以整张表可以塌成一个 `int`，空间从 O(n) 降到 O(1)。这个「滚动」优化就是 #70、#62、#64 那批 DP 反复练过的那一步。

## 关键：状态为什么定义成「以 i 结尾」

「最大子数组和」本身不好递推——`f(i)` 定义成「前 i 个元素里的最大子数组和」时，你没法从 `f(i-1)` 推出 `f(i)`，因为不知道那个最优子数组有没有顶到 i-1。

改成「**必须以 i 结尾**」，选择就只剩两个：接着 `i-1` 的那段往后延，或者从 i 自己重新开始。二选一取大者，递推立刻成立。代价是最终答案不是 `best[n-1]`，而是整张 `best` 表的最大值——这正是 ex2 的活。

这个「加一个『必须以某处结尾/开头』的限制，把不可递推的问题变成可递推的」是 DP 里最常用的手法之一，值得记住。

这个算法有个名字叫 Kadane 算法。

## 操作步骤

1. 依次填 `exercises/` 下的 TODO，跑 `.\tools\run.ps1 53 ex1`、`.\tools\run.ps1 53 ex2`。
2. 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 53 solution`。
3. 通过后把 `class Solution { ... };` 粘到 LeetCode 提交。

## 复杂度目标

时间 O(n)，额外空间 O(1)（滚动变量）。先写 O(n) 空间的建表版也行，跑通了再压。

## 易错点

- **初值不能用 0**。`nums` 可以全是负数（如 `[-3,-1,-2]`，答案 -1），把最大值初始化成 0 会返回 0。无论是 `best` 还是滚动变量，都用 `nums[0]` 起手，循环从下标 1 开始。
- 局部变量**不要叫 `max` / `min` / `count`**。有 `using namespace std;` 在，这些名字已经被标准库函数占了，报错会变成「overloaded function with no contextual type information」之类完全看不出根因的东西。用 `best` / `cur` 这种名字。
- `max(a, b)` 要求两个参数类型完全一致，混着 `int` 和 `size_t` 会推导失败。
- 题目要求返回的是**和**，不是子数组本身。

## 卡住了

先自己撑十分钟。别直接翻 `_reference/`。

