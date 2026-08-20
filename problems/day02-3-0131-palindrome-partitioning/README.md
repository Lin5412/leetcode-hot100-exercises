# 131. Palindrome Partitioning

- 难度 Medium | 分组 Backtracking | 第 2 天第 3 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/palindrome-partitioning/

## 题意

把字符串 `s` 切成若干段，要求每一段都是回文串。返回所有可行的切法。

例：`s = "aab"` 的答案是 `[["a","a","b"], ["aa","b"]]`。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_substr` | `s.substr(pos, len)`：第二个参数是**长度**不是终点下标。闭区间 `[lo, hi]` 要写成 `s.substr(lo, hi - lo + 1)` |
| `ex2_is_palindrome` | 双指针判回文，参数是两个下标而不是一个子串（不用为了看一眼就拷贝一份） |
| `ex3_all_partitions` | 切法的枚举本身：把「所有切法」全部走一遍，暂时不管回文 |

本题 = ex3 的走法 + 一行 `if (!isPal(...)) continue;` 剪枝。这是回溯题的常见拆法：先把「全部可能」的走法写对，再加过滤条件。

## 这题和 #17 的回溯有什么不一样

#17 每层的选择是「这一位填哪个字母」，选项个数固定。本题每层的选择是「下一段有多长」，长度从 1 一直到剩余部分的全长。递归携带的状态只有一个下标 `start`：下一段从哪里开始。这就是「变长切分」这一类题的统一写法。

## 操作步骤

1. 按顺序填 `exercises/` 里的 TODO，每个跑 `.\tools\run.ps1 131 ex1`（ex2、ex3 同理）。
2. 三个 exercise 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 131 solution`。
3. 本地通过后把 `class Solution { ... };` 整块（连同 `private:` 里的辅助函数，但不要带 `main`）粘到 LeetCode 提交。

## 复杂度目标

长度 n 的字符串有 `2^(n-1)` 种切法（每两个相邻字符之间切或不切）。加上每次判回文和拷贝结果的开销，整体 O(n · 2^n)。题目限制 `n ≤ 16`，够用。

## 易错点

- `substr` 的第二个参数是长度。写成 `s.substr(start, end)` 编译能过、结果全错，是本题第一大坑。
- 递归要走到 `end + 1`，不是 `end`。传 `end` 会让子问题不缩小，程序直接卡死。
- 判回文的循环条件是 `lo < hi` 而不是 `lo <= hi`：两个指针撞在同一个字符上时已经没得比了。
- 单个字符永远是回文，所以答案里一定包含「全切成单字符」这一种，永远不会返回空列表。

## 卡住了

先自己撑十分钟。别直接翻 `_reference/`。

