# 51. N-Queens

- 难度 **Hard** | 分组 Backtracking | 第 1 天第 5 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/n-queens/

## 题意

在 n × n 棋盘上放 n 个皇后，使任意两个皇后不能互相攻击（同行、同列、同对角线都算攻击）。返回所有不同的摆法，每个摆法是一个 `vector<string>`：n 行，每行 n 个字符，皇后位置写 `'Q'`，其余写 `'.'`。

这是 Backtracking 组唯一一道 Hard，但它其实是这一组最"死板"的一题：走法和 #17、#22、#39、#46 完全一样，只是判断条件复杂一点。切成了三个 exercise。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_build_board` | 输出格式：`vector<string> b(n, string(n, '.'))` 造棋盘，`b[r][c] = 'Q'` 落子 |
| `ex2_attack_check` | 冲突判定：同列 `c1 == c2`，同对角线 `abs(r1-r2) == abs(c1-c2)` |
| `ex3_place_row_by_row` | 逐行回溯的走法（只统计解的个数，用 n=8 时的 92 自查）。这道 exercise 直接把 ex2 的函数抄给你了，你只写走法 |

本题 = ex3 的走法，把 `++total` 换成「用 ex1 造棋盘并存进 `res`」。

## 关键简化：一行一个皇后

不要去想「在 n² 个格子里选 n 个」。因为每行必须恰好一个皇后，所以只需要**逐行决定这一行的皇后放在哪一列**，用一个 `vector<int> queenCol` 记录，`queenCol[r]` 就是第 r 行的列号。搜索深度固定为 n，同行冲突自动不存在。这一步想通，题目就退化成前四题同一个模板。

## 操作步骤

1. 依次填 `exercises/` 下的 TODO，每个跑 `.\tools\run.ps1 51 ex1`（ex2、ex3 同理）。
2. 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 51 solution`。
3. 通过后把 `class Solution { ... };` 粘到 LeetCode 提交（`private:` 里的辅助函数一起带上）。

## 复杂度目标

`isAttacked` 是 O(n) 的扫描，整体是 O(n! · n) 量级。n ≤ 9，这样写完全够用。

进阶（不必现在做）：用三个布尔数组分别标记「列」「`r - c` 对角线」「`r + c` 对角线」，可以把判定降到 O(1)。`ex2_attack_check` 的注释里写了这个恒等式的来历。

## 易错点

- 返回类型是 `vector<vector<string>>`（每个解是一组行），不是 `vector<string>`。
- `r - c` 会是负数，若要用它做数组下标必须加偏移 `n - 1`。本题的扫描写法用不到这一点。
- n = 2、n = 3 无解，必须返回空的 `[]` 而不是崩溃。

## 卡住了

这题卡住是正常的，不要硬耗超过二十分钟。

