# 4. Median of Two Sorted Arrays

- 难度 **Hard** | 分组 Binary Search | 第 2 天第 4 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/median-of-two-sorted-arrays/

## 先做后面三题

**建议先跳过本题，按 #35 → #34 → #33 → #4 的顺序做。** 官网把这题排在 Binary Search 组的第一位，但它是整组里最难的一道，而且要用到 #35 的循环模板。#35 是 Easy，十分钟能写完，写完再回来看这题会顺很多。跳着做不影响任何东西。

## 题意

给两个各自有序的整数数组 `nums1`、`nums2`，返回把它们合起来之后的中位数。要求时间复杂度 O(log(m+n))。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_merge_and_median` | 归并两个有序数组；以及「中位数」到底怎么算：奇偶分支 + `/ 2.0` 而不是 `/ 2` |
| `ex2_cut_sentinels` | 把问题改写成「在哪里切一刀」：切口两侧的四个值、越界时用 `INT_MIN` / `INT_MAX` 顶上、以及切口正确的判定条件 |
| `ex3_find_cut` | 对切口位置做二分：一个未知量 `i`，三分支调整。二分的模板和 #35 一样，只是比较的东西换了 |

本题 = ex3 找到切口 + ex1 的奇偶分支把切口两边的值算成中位数。另外要记得先把短的那个数组换到前面。

## 核心思路（这一步想不通就做不下去）

不要想「怎么找第 k 小」。换个角度：中位数就是一条把合并后的数组切成**左右两半、左半边每个数都不大于右半边每个数**的线。

- 左半边的元素个数是固定的：`half = (m + n + 1) / 2`。
- 在 `nums1` 里切 `i` 个到左边，那么 `nums2` 必须切 `j = half - i` 个到左边。**未知量只有一个 `i`**，范围 `[0, m]`。
- 切口正确 ⟺ `nums1[i-1] <= nums2[j]` 且 `nums2[j-1] <= nums1[i]`。
- `i` 太大就往左调，太小就往右调 —— 这就是二分。

`i` 只有 `m + 1` 种取值，所以二分的复杂度是 O(log min(m, n))，比 O(log(m+n)) 还好。

## 操作步骤

1. 先做 #35（再顺手做 #34、#33），回来按顺序填 `exercises/` 的 TODO，每个跑 `.\tools\run.ps1 4 ex1`。
2. 三个 exercise 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 4 solution`。
3. 本地通过后把 `class Solution { ... };` 整块（连同 `private:` 里的两个辅助函数，不要带 `main`）粘到 LeetCode 提交。

`solution.cpp` 的 `leftMax` / `rightMin` 已经写好放在 `private:` 里了（ex2 已经练过），你只写主方法。

## 复杂度目标

O(log min(m, n)) 时间，O(1) 额外空间。

顺带一提：题目虽然要求 O(log(m+n))，但 `m + n ≤ 2000`，ex1 那个先归并再取中位数的 O(m+n) 解法在 LeetCode 上是能 AC 的。**先写它，再写快的**，两个结果对不上时你就知道快的那版哪里错了。

## 易错点

- `(a + b) / 2` 是整数除法，`(3 + 4) / 2` 等于 3。要写 `/ 2.0`。
- 二分的上界是 `hi = m` 而不是 `m - 1`：「一个都不切给左边」和「全切给左边」都是合法的切法。
- 必须保证 `nums1` 是**短的**那个，否则 `j = half - i` 会算出负数或超过 `n`。参考解用一句 `if (nums1.size() > nums2.size()) return findMedianSortedArrays(nums2, nums1);` 解决。
- 某个数组可以是空的（`0 <= m`），但两个不会同时为空。`INT_MIN` / `INT_MAX` 哨兵天然处理了空数组，不用特判。
- 别把 `INT_MIN` 和 `INT_MAX` 加在一起。参考解里不会发生：总数为偶数时左右两边都至少有一个真实元素。

## 卡住了

这是 Binary Search 组里最难的一题，卡住很正常，别硬耗超过二十分钟。

