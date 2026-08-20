# 438. Find All Anagrams in a String

- 难度 Medium | 分组 Sliding Window | 第 16 天第 5 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/find-all-anagrams-in-a-string/

## 题意

给两个只含小写字母的字符串 `s` 和 `p`，找出 `s` 中所有是 `p` 的字母异位词（anagram，即字母及其个数完全相同、顺序任意）的子串，返回它们的起始下标。顺序任意。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_letter_count` | 26 长度的计数数组：`vector<int> cnt(26, 0)`，`cnt[c - 'a'] += 1`，以及两个 `vector<int>` 可以直接用 `==` 整体比较 |
| `ex2_fixed_window_slide` | 定长窗口的滑动机制：进来 `nums[i]`、出去 `nums[i - k]`，答案在 `i >= k - 1` 时开始产生 |

本题 = ex1 的计数表 + ex2 的滑动，两个计数表相等时记下 `i - m + 1`。

## 思路

「是不是异位词」等价于「字母计数表相同」，所以先给 `p` 算一张表 `need`。然后让一个长度固定为 `p.size()` 的窗口在 `s` 上滑，维护窗口内的计数表 `have`：右端进一个字母就 `+1`，左端出一个字母就 `-1`。每次窗口满时比较 `have == need`。

不要每个窗口都重新数一遍（那是 O(n·m)）。窗口每移动一格只有两个字母发生变化，这就是定长滑窗的全部意义。

## 操作步骤

1. 依次填 `exercises/` 下的 TODO，每个跑 `.\tools\run.ps1 438 ex1`（ex2 同理）。
2. 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 438 solution`。
3. 通过后把 `class Solution { ... };` 整块（不要带下面的 `main`）粘到 LeetCode 提交。

## 复杂度目标

设 n = `s.size()`，m = `p.size()`。时间 O(26n)，即 O(n)：每步的 `have == need` 是固定 26 次比较，与 n 无关。空间 O(1)（两张 26 长度的表）。

## 易错点

- `p` 比 `s` 长时直接返回空数组，否则 `i - m` 会成负数下标。
- `s.size()` 是 `size_t`（无符号）。要么全程和另一个 `size()` 比，要么一开始就 `int n = (int)s.size();` 转成 int 再用。混着写会在 `i - m` 上翻车。
- 记录的是窗口**起点** `i - m + 1`，不是当前的 `i`。
- 两个 `vector<int>` 用 `==` 比较是整体逐元素比较，不是比指针，放心写。手写 26 次 `if` 只会更容易错。

## 卡住了

别直接翻 `_reference/`。

