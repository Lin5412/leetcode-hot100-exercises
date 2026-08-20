# 128. Longest Consecutive Sequence

- 难度 Medium | 分组 Hashing | 第 11 天第 4 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/longest-consecutive-sequence/

## 题意

给一个无序数组 `nums`，求最长的「连续整数」序列的长度（元素不必在数组里相邻，只要数值上连续）。**题目要求 O(n) 时间**，所以排序（O(n log n)）虽然能过，但不算达标。

例：`[100,4,200,1,3,2]` → 4，即 `1,2,3,4`。

## 思路：只从连续段的起点开始数

把所有值扔进 `unordered_set`，于是「x 在不在」是 O(1)。朴素做法是对每个 x 往上数 `x+1, x+2, ...`，但那样一段长为 L 的连续段会被数 L 次，最坏 O(n²)。

关键的一刀：**只有当 `x - 1` 不在集合里时，x 才是一段的起点，才值得往上数。**

```
for x in set:
    if (x - 1) 在集合里:  跳过        // x 是段中间的元素，交给它的起点去数
    否则:                  从 x 一路数上去，更新答案
```

这样每一段只被数一次，所有 while 循环的总步数加起来不超过集合大小，整体是 O(n)。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_set_basics` | `unordered_set` 的机械用法：用迭代器对从 vector 直接构造、`insert`、`count`（set 没有 `[]`）、`size`、范围 for |
| `ex2_run_starts` | 起点判据 `seen.count(x - 1) == 0` 单独练一遍；注意要遍历 **set** 而不是原数组，重复值才只算一次 |
| `ex3_run_length` | 往上数的 while 循环：`while (seen.count(cur) > 0) { ++len; ++cur; }` |

本题 = ex2 挑出起点 + 对每个起点跑 ex3 + 取最大值。注意集合只建一次，别在循环里反复建（那才是真的 O(n²)）。

## 操作步骤

1. 依次填 `exercises/` 下的 TODO，每个跑 `.\tools\run.ps1 128 ex1`（ex2、ex3 同理）。
2. 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 128 solution`。
3. 通过后把 `class Solution { ... };` 粘到 LeetCode 提交。

## 复杂度目标

时间 O(n)，额外空间 O(n)。

为什么带 while 循环还是 O(n)：外层只对「起点」进入 while，而每个元素在整个算法中最多被 while 内层访问一次（属于且仅属于一段）。两层循环的总代价是线性的，不是相乘的——这类「均摊」论证以后还会反复遇到。

## 易错点

- **`unordered_set` 只能建一次**，放在两层循环之外。ex1/ex2/ex3 各自建了一次是因为它们是独立的小题。
- 起点判据别写反：`x - 1` **不在**集合里，x 才是起点。判据写反的话所有非起点都被数，直接退化成暴力。
- 数组可能有重复值（`[1,0,1,2]` 答案是 3），遍历集合而不是数组就自动去重了。
- 数组可能为空，答案 0。参考解里 `best` 初值 0，天然覆盖。
- 变量别叫 `count` / `size`。参考解用 `len` / `cur` / `best`。

## 卡住了

这题的「只从起点数」是 Hashing 组里唯一一个真正需要想一下的判据。先自己撑十分钟，别直接翻 `_reference/`。

