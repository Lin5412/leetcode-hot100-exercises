# 42. Trapping Rain Water

- 难度 **Hard** | 分组 Two Pointers | 第 18 天第 3 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/trapping-rain-water/

## 题意

`height[i]` 是第 `i` 根柱子的高度，每根柱子宽 1。下雨之后柱子之间的凹陷会积水，问总共能积多少水。

例：`[0,1,0,2,1,0,1,3,2,1,2,1]` → 6。

## 关键简化：不要去找「水坑」

直觉上会想去识别一个个水坑、找出它们的左右边界、算梯形面积——那条路很难写对（水坑会嵌套）。

**按列拆**才是正路：单独看第 `i` 列，它上面的水面高度由「它左边最高的柱子」和「它右边最高的柱子」中**较矮**的那根决定（高的那边挡得住，矮的那边会溢出）。减掉柱子本身占的高度，就是这一列的水量：

```
water[i] = min(leftMax[i], rightMax[i]) - height[i]
```

这里 `leftMax[i]` 是 `height[0..i]` 的最大值（**包含 i 自己**），`rightMax[i]` 是 `height[i..n-1]` 的最大值。包含自己的好处是这个差值永远 ≥ 0，不用担心负数。

总水量就是把每一列加起来。整道题就没有「水坑」这个概念了。

剩下的问题只是：怎么快速拿到每一列的 `leftMax` 和 `rightMax`。每次现扫是 O(n²)（n 到 2e4，4e8 次操作，会 TLE），而前缀最大值可以一遍递推出来。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_max_in_range` | 区间最大值 + `best = max(best, v[i])` 的滚动写法，以及空区间返回 0 的边界约定 |
| `ex2_column_water` | 单列水量公式 `max(0, min(leftMax, rightMax) - height)`，以及按列求和 |
| `ex3_prefix_suffix_max` | 前缀最大值数组一遍递推 `res[i] = max(res[i-1], v[i])`，以及它的镜像（倒序循环） |

本题 = ex3 造出两个数组 + ex2 按列求和。

## 操作步骤

1. 依次填 `exercises/` 下的 TODO，每个跑 `.\tools\run.ps1 42 ex1`（ex2、ex3 同理）。
2. 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 42 solution`。
3. 通过后把 `class Solution { ... };` 粘到 LeetCode 提交。

## 复杂度目标

时间 O(n)，额外空间 O(n)（两个辅助数组）。

进阶（不必现在做）：这题还有 O(1) 空间的双指针解法和单调栈解法，`_reference/notes.md` 里讲了。先把前缀数组这版写对。

## 易错点

- **倒序循环的计数器必须是 `int`**，不能是 `size_t`。`for (size_t i = n - 2; i >= 0; --i)` 里 `i >= 0` 恒真，减到 0 之后会回绕成天文数字然后越界。
- 递推前要先给 `leftMax[0]` 和 `rightMax[n-1]` 赋初值（就是 `height` 的首尾元素），否则第一步 `max(res[i-1], ...)` 读的是未定义内容。
- `leftMax` / `rightMax` 的定义要**包含自己**。若定义成严格左边、严格右边，差值可能为负，必须再套一层 `max(0, ...)`，否则总量会算少。
- n = 1 时答案是 0，别在 `n - 2` 这类下标上出界（初值赋完之后循环自然不执行）。
- 最高的柱子那一列水量恰好是 0（`min(leftMax, rightMax)` 就等于它自己），这可以拿来自查公式有没有写反。

## 卡住了

这题是 Two Pointers 组唯一的 Hard，卡住很正常，别硬耗超过二十分钟。别直接翻 `_reference/`。

