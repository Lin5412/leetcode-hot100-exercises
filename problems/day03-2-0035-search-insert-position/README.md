# 35. Search Insert Position

- 难度 Easy | 分组 Binary Search | 第 3 天第 2 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/search-insert-position/

## Binary Search 组先做这一题

官网把它排在 Binary Search 组的最后，但它是整组的地基：**#4、#33、#34 用的都是这里的循环**。Binary Search 组建议按 #35 → #34 → #33 → #4 的顺序做，#74、#153 随后。

## 题意

升序、元素互不相同的数组里找 `target`。找到就返回下标；找不到就返回「它应该被插到哪个位置」才能保持有序。要求 O(log n)。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_binary_search_exact` | 二分查找的闭区间模板本身：`lo`、`hi`、`mid` 三个变量和三条分支 |
| `ex2_loop_exit_state` | 循环结束时 `lo` 和 `hi` 停在哪。看懂输出，本题就做完了 |

本题 = ex1 的循环，把结尾的 `return -1` 换成 ex2 告诉你的那个值。

## 操作步骤

1. 填 `exercises/ex1_binary_search_exact.cpp`，跑 `.\tools\run.ps1 35 ex1`。
2. 填 `exercises/ex2_loop_exit_state.cpp`，跑 `.\tools\run.ps1 35 ex2`。**盯着它期望的那几组数看一分钟**，别只求跑绿。
3. 写 `solution.cpp`，跑 `.\tools\run.ps1 35 solution`。
4. 本地通过后把 `class Solution { ... };` 整块粘到 LeetCode 提交。

## 复杂度目标

时间 O(log n)，空间 O(1)。

## 要背下来的三行

```cpp
int lo = 0, hi = (int)nums.size() - 1;
while (lo <= hi) {
    int mid = lo + (hi - lo) / 2;
```

- `hi` 是**最后一个合法下标**，所以是 `size() - 1`，配 `lo <= hi` 的闭区间循环。
- `mid` 永远写 `lo + (hi - lo) / 2`，不写 `(lo + hi) / 2`（后者在大下标时会溢出）。
- `size()` 是无符号数。空数组上 `nums.size() - 1` 不是 `-1`，而是一个天文数字，所以**先转 `int` 再减**。

## 易错点

- 收缩必须是 `mid + 1` / `mid - 1`，不能写成 `lo = mid` 或 `hi = mid`：`mid` 已经比过了，不排除掉就会死循环。
- 循环正常结束（没找到）时 `lo` 就是插入位置，`hi` 恰好是 `lo - 1`。这不是巧合，理由在 `_reference/notes.md` 里。
- target 比所有元素都大时答案是 `n`（数组长度），这是一个合法返回值，别当成越界去特判。

## 卡住了

先自己撑十分钟。

