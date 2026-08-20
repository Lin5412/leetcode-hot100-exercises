# 118. Pascal's Triangle

- 难度 Easy | 分组 Dynamic Programming | 第 8 天第 1 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/pascals-triangle/

## 题意

给 numRows（≤ 30），返回帕斯卡三角的前 numRows 行。第 i 行（从 0 数）有 i+1 个数，两端是 1，中间每个数等于它正上方两个数之和。

numRows = 5 时答案是 `[[1],[1,1],[1,2,1],[1,3,3,1],[1,4,6,4,1]]`。

建议排在 #70 之后做。它的算法只有一行，真正要练的是**把状态从「一格」抬高到「一行」**，以及**原地更新时循环方向为什么突然重要**——后者在后面的背包类问题里会决定成败。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_build_rows` | 输出格式：`vector<vector<int>> res;` + `vector<int> row(len, 1);` + `res.push_back(row);` |
| `ex2_next_row` | **转移**：整行作为状态，由上一行算出下一行；两端的 1 是边界 |
| `ex3_update_in_place` | **顺序**：同一个 vector 原地变成下一行，必须**从右往左**扫，否则读到的是刚被自己改掉的值 |

本题 = ex1 的容器 + ex2（或 ex3）的一次转移，循环 numRows 次。

## 操作步骤

1. 按 ex1 → ex3 的顺序填 `exercises/`，每个跑 `.\tools\run.ps1 118 ex1`（ex2、ex3 同理）。
2. 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 118 solution`。
3. 通过后把 `class Solution { ... };` 粘到 LeetCode 提交。

## 复杂度目标

时间 O(numRows²)（输出本身就这么大，逃不掉），空间 O(numRows²) 即答案本身。

## 易错点

- 第 i 行有 **i+1** 个数，不是 i 个。
- 中间那段的下标范围：新行长度是 n+1，只有下标 1..n-1 有「左上 + 右上」两个父亲，两端固定是 1。
- `vector<int> row(i + 1, 1);` 这行括号和分号写全；它把两端的 1 顺手也填好了，你只需要改中间。
- `res.push_back(row)` 是**拷贝**，push 完可以放心复用 `row`。
- 原地更新（ex3）必须 `for (int j = n - 2; j >= 1; --j)`。写成从左往右，`row[j-1]` 已经被上一步改成新值了，结果会静默变成另一个数列。
- `size()` 是无符号的，和 int 比会有 `-Wall` 告警，取出来时先 `(int)` 转一下。

## 卡住了

先自己撑十分钟。还不行就回到对应 exercise 的 TIPS 重读一遍，需要的语法和思路都写在那里。仍然没有头绪，再去看 `_reference/`。

