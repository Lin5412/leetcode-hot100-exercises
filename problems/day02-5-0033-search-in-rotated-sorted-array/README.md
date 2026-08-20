# 33. Search in Rotated Sorted Array

- 难度 Medium | 分组 Binary Search | 第 2 天第 5 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/search-in-rotated-sorted-array/

## 题意

一个升序、元素互不相同的数组，被在某个未知位置「旋转」过：`[0,1,2,4,5,6,7]` 左旋 3 位变成 `[4,5,6,7,0,1,2]`。在这样的数组里找 `target`，返回下标，找不到返回 `-1`。要求 O(log n)。

建议先做 #35（Easy），那道题的循环模板是本题的骨架。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_rotation_point` | 旋转数组的结构：它是两段升序拼起来的，最小值就在第二段的开头。用 `nums[mid]` 与 `nums[hi]` 比较来二分 |
| `ex2_sorted_half` | 本题每一步要用的两个判断：哪一半是有序的（`nums[lo] <= nums[mid]`）、target 在不在某个值区间里 |

本题 = #35 的二分循环 + ex2 的两个判断组合出的「往左还是往右」。

## 核心思路

以 `mid` 切一刀，**两半里至少有一半是完整升序的**（断点只可能在一边）。所以每一步：

1. 先看 `[lo, mid]` 是不是升序（`nums[lo] <= nums[mid]`）；
2. 有序的那一半，值的范围是已知的两个端点，于是能 O(1) 判断 target 是否可能在里面；
3. 在里面就搜那一半，不在就搜另一半。

无论走哪个分支，搜索区间都少一半，所以还是 O(log n)。

## 操作步骤

1. 按顺序填 `exercises/` 里的 TODO，跑 `.\tools\run.ps1 33 ex1`、`.\tools\run.ps1 33 ex2`。
2. 两个 exercise 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 33 solution`。
3. 本地通过后把 `class Solution { ... };` 整块粘到 LeetCode 提交。

## 复杂度目标

时间 O(log n)，空间 O(1)。

## 易错点

- 区间判断的开闭要和「`nums[mid]` 已经单独比过」对齐。参考解里左半有序时写的是 `nums[lo] <= target && target < nums[mid]`：左端闭、右端开，因为 `mid` 本身在循环开头已经比过了。
- 判断有序用 `<=` 而不是 `<`：`lo == mid` 时（区间只剩一两个元素）也必须算作有序，否则会漏解。
- 不要试图先找旋转点再在两段上分别二分。那样能过，但要写两遍二分，边界更容易错。ex1 让你找旋转点只是为了看清结构。
- 别拿 `nums[mid]` 和 `nums[lo]` 去判断「最小值在哪半」（ex1 那个循环）：完全没旋转的数组也满足 `nums[mid] >= nums[lo]`，这个比较有盲区。和右端 `nums[hi]` 比才没有。

## 卡住了

先自己撑十分钟。

