# 74. Search a 2D Matrix

- 难度 Medium | 分组 Binary Search | 第 3 天第 3 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/search-a-2d-matrix/

## 题意

给一个 m × n 的整数矩阵，它满足两条性质：每一行从左到右非递减；每一行的第一个数都大于上一行的最后一个数。判断 `target` 是否在矩阵里，返回 `true` / `false`。要求 O(log(m·n))。

关键是读懂这两条性质合起来的含义：**把矩阵按行首尾相接读下来，就是一个完整有序的长度为 m·n 的序列**。所以这题本质上是「在一个有序数组里二分」，只是数组是虚拟的，第 k 个元素要用除法和取余算出它在第几行第几列。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_matrix_flat_index` | 二维与一维的换算：`k / cols`、`k % cols`，以及 `vector<vector<int>>` 的 `size()` 用法 |
| `ex2_binary_search_core` | 闭区间二分模板 `while (lo <= hi)`，以及防溢出的 `mid = lo + (hi - lo) / 2` |

本题 = ex2 的循环在 `0 .. m*n-1` 上跑，取值时用 ex1 的换算。

## 操作步骤

1. 按顺序打开 `exercises/` 里的文件，只填 `// TODO` 下面那段。文件顶部的 TIPS 就是你需要的全部语法。
2. 每写完一个就跑：`.\tools\run.ps1 74 ex1`（换成 ex2）。绿了再进下一个。
3. 两个 exercise 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 74 solution`。
4. 本地通过后，把 `class Solution { ... };` 整块（不要带下面的 `main`）粘到 LeetCode 提交。

## 复杂度目标

时间 O(log(m·n))，额外空间 O(1)。

先逐行找到候选行、再在行内二分，是 O(log m + log n) 的两段写法，复杂度同级，也算对。但把矩阵当成一维数组只用写一次二分，代码更短，本题按这个写。

## 易错点

- 二分的三个分支必须都把 `lo` 或 `hi` 挪过 `mid`，否则死循环。写 `hi = mid` 而不是 `hi = mid - 1` 在这个闭区间模板里就会卡住。
- `matrix.size()` 返回 `size_t`（无符号），和 `int` 一起算会有警告。像 TIPS 里那样一次性 `(int)` 转成 `int` 再用。
- 函数签名是 `vector<vector<int>>& matrix`，非常量引用**只能绑具名变量**。本地测试时先 `vector<vector<int>> m = {{1, 3}, {5, 7}};` 再传 `m`，直接把花括号字面量写进调用会编译失败（这个坑在 #17 一组里已经踩过一次）。

## 卡住了

先自己撑十分钟。别直接翻 `_reference/`。

