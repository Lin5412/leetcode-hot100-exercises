# 79. Word Search

- 难度 Medium | 分组 Backtracking | 第 2 天第 2 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/word-search/

## 题意

给一个 `m × n` 的字符网格 `board` 和一个字符串 `word`，问 `word` 能不能在网格里「走」出来：从任意格子出发，每步只能走到上下左右相邻的格子，同一个格子不能重复使用。能走出来返回 `true`，否则 `false`。

这是 #17 那套回溯模板的第一次变形，两个新东西：走的是二维网格（不是一维的「第 depth 位」），以及只要找到一个答案就可以立刻停（不用收集全部）。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_grid_neighbors` | 网格四方向移动：`dr` / `dc` 方向数组 + 四条边界检查。所有网格搜索都从这里开始 |
| `ex2_mark_and_restore` | `vector<vector<bool>> seen` 的构造，以及「进入前标记、退出后清除」——网格上的 un-choose |
| `ex3_bool_short_circuit` | 返回 `bool` 的搜索：`if (dfs(...)) return true;` 提前返回。故意用了一道非网格题，因为要练的是这个形状 |

本题 = ex1 的走法 + ex2 的标记 + ex3 的提前返回 + 一层「每个格子都试一次起点」的循环。

## 操作步骤

1. 按顺序填 `exercises/` 里的 TODO，每个跑 `.\tools\run.ps1 79 ex1`（ex2、ex3 同理）。绿了再进下一个。
2. 三个 exercise 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 79 solution`。
3. 本地通过后把 `class Solution { ... };` 整块（不要带下面的 `main`）粘到 LeetCode 提交。

## 复杂度目标

设网格 `m × n`，单词长 L。最坏 O(m · n · 3^L)：每个格子都当一次起点，每步除了来路还有 3 个方向可走。题目限制 `m, n ≤ 6`、`L ≤ 15`，这个复杂度足够。

## 易错点

- **四条边界都要查**。只查 `nr` 忘了 `nc`，程序不会崩，只会读到隔壁行的字符然后给出错误答案。
- **回溯时必须把 `seen[r][c]` 改回 `false`**。忘了不会报错，只会让后面的分支以为格子还被占着，于是「明明存在的单词」返回 `false`。搜索结果偏少，第一个怀疑对象就是这一行。
- `board.size()` 和 `board[0].size()` 是无符号数，先 `(int)` 转成 int 再用，否则和 `nr < 0` 混在一起比较会出怪事。
- 递归调用必须写成 `if (dfs(...)) return true;`。只写 `dfs(...);` 一行把返回值丢了，编译器不会警告，函数会永远返回 `false`。

## 卡住了

先自己撑十分钟。别直接翻 `_reference/`。

