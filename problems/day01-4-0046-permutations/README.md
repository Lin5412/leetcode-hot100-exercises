# 46. Permutations

- 难度 Medium | 分组 Backtracking | 第 1 天第 4 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/permutations/

## 题意

给一个**元素互不相同**的整数数组，返回它的所有全排列。返回顺序任意。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_used_flags` | `vector<bool> used(n, false)` 的声明与读写；下标循环里跳过已标记的元素 |
| `ex2_count_permutations` | 排列的回溯走法本身（只计数，不收集），用 n! 自查 |

本题 = ex2 的走法，把 `++total` 换成「`path.push_back` 记录 + `res.push_back(path)` 快照」。

## 为什么这里不能用 start 下标

第 39 题用 `start` 是因为组合不关心顺序，必须强制只向后走。排列恰恰关心顺序，`[1,2]` 和 `[2,1]` 是两个不同答案，所以每层都要能回头看所有元素，只是不能重复取同一个位置 —— 这就是 `used` 数组存在的理由。这两题放在一起做，就是为了把这个区别钉死。

## 操作步骤

1. 依次填 `exercises/` 下的 TODO，每个跑 `.\tools\run.ps1 46 ex1`（ex2 同理）。
2. 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 46 solution`。
3. 通过后把 `class Solution { ... };` 粘到 LeetCode 提交。

## 复杂度目标

时间 O(n · n!)，额外空间 O(n)。n ≤ 6。

## 易错点

- `used[i] = true` 与 `used[i] = false` 必须配对，且 `false` 要写在递归**之后**。
- `path.pop_back()` 和 `used[i] = false` 两个撤销动作都不能漏。
- `vector<bool>` 在 C++ 里是特化的位压缩容器，读写正常，但不要写 `bool& f = used[i];`，那样编译不过。

## 卡住了

先自己撑十分钟。还不行就回到对应 exercise 的 TIPS 重读一遍，需要的语法和思路都写在那里。仍然没有头绪，再去看 `_reference/`。

