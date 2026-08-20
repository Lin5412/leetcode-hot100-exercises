# 34. Find First and Last Position of Element in Sorted Array

- 难度 Medium | 分组 Binary Search | 第 3 天第 1 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/find-first-and-last-position-of-element-in-sorted-array/

## 题意

非递减（可以有重复）的数组里，找 `target` 第一次和最后一次出现的下标，返回 `[first, last]`；不存在返回 `[-1, -1]`。要求 O(log n)。

建议先做 #35。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_lower_bound` | 「第一个 >= target 的下标」。半开区间模板 `while (lo < hi)` + `hi = mid`，答案可以是 `n` |
| `ex2_upper_bound` | 「第一个 > target 的下标」。和 ex1 只差一个 `=` |

本题 = 两次调用 + 一句「target 到底在不在」的判断。

## 核心思路

有重复元素时，「target 的下标」是没有定义的，所以不要再找**值**，改成找**边界**：

- `lowerBound` = 第一个 `>= target` 的位置
- `upperBound` = 第一个 `> target` 的位置

于是 target 恰好占据半开区间 `[lowerBound, upperBound)`，一切都从这里读出来：

- 出现次数 = `upperBound - lowerBound`
- 首次出现 = `lowerBound`，最后一次 = `upperBound - 1`
- 不存在 ⟺ 两者相等（也可以判 `lowerBound == n || nums[lowerBound] != target`）

## 操作步骤

1. 按顺序填 `exercises/` 里的 TODO，跑 `.\tools\run.ps1 34 ex1`、`.\tools\run.ps1 34 ex2`。
2. 两个 exercise 全绿后写 `solution.cpp`。注意 `solution.cpp` 的 `private:` 里要**把你自己写的两个函数抄进去**，跑 `.\tools\run.ps1 34 solution`。
3. 本地通过后把 `class Solution { ... };` 整块（连同两个辅助函数）粘到 LeetCode 提交。

## 复杂度目标

时间 O(log n)（两次二分），空间 O(1)。

## 两个模板的区别（本题最值得记住的东西）

| | #35 的模板 | 边界模板 |
|---|---|---|
| 区间 | 闭区间 `[lo, hi]` | 半开区间 `[lo, hi)` |
| `hi` 初值 | `n - 1` | `n` |
| 循环条件 | `lo <= hi` | `lo < hi` |
| 收缩 | `lo = mid + 1` / `hi = mid - 1` | `lo = mid + 1` / `hi = mid` |
| 结束时 | 区间为空，`lo` 是插入位置 | 区间缩成一点，`lo` 就是答案 |

关键在那个不对称：**一边越过 `mid`，另一边落在 `mid` 上**。写成 `hi = mid - 1` 会把答案本身丢掉；写成 `lo = mid` 则可能死循环。

## 易错点

- 答案可能是 `n`（数组里所有元素都比 target 小），所以 `hi` 从 `n` 开始而不是 `n - 1`。
- `nums` 可以是空数组，两个函数都必须返回 0，不能崩。参考解的循环天然处理了这一点（一次都不进循环）。
- 拿到 `first` 之后**先判 `first == (int)nums.size()`**，再去取 `nums[first]`。反过来写就是越界访问。
- `nums.size()` 是无符号数，和 `int` 比较前先 `(int)` 转换。

## 卡住了

先自己撑十分钟。

