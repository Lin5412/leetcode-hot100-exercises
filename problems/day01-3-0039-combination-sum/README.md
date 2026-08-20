# 39. Combination Sum

- 难度 Medium | 分组 Backtracking | 第 1 天第 3 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/combination-sum/

## 题意

给一个**互不相同**的正整数数组 `candidates` 和目标值 `target`，返回所有和为 `target` 的组合。同一个数可以**无限次重复选取**。两个组合只要元素的可重集不同就算不同，返回顺序任意。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_path_snapshots` | `vector<vector<int>>` 与 `path` 的增删；以及 `res.push_back(path)` 存的是副本这件事 |
| `ex2_start_index` | `start` 下标：传 `i` 表示可重复选，传 `i + 1` 表示每个元素只用一次。本题用前者 |
| `ex3_sort_and_break` | `sort(v.begin(), v.end())` 的写法；排序之后「太大了」就可以 `break` 而不是 `continue` |

本题 = 排序 + ex2 的 `start` 循环 + ex3 的 break 剪枝，递归时把 `remain` 减掉当前选的数，`remain == 0` 就收一个答案。

## 操作步骤

1. 依次填 `exercises/` 下的 TODO，每个跑 `.\tools\run.ps1 39 ex1`（ex2、ex3 同理）。
2. 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 39 solution`。
3. 通过后把 `class Solution { ... };` 粘到 LeetCode 提交。

## 复杂度目标

指数级，上界约 O(n^(target/min)) 量级；剪枝之后实际很快。额外空间 O(target/min) 递归深度。

## 易错点

- 不传 `start`、每层都从 0 开始循环，会把 `[2,3]` 和 `[3,2]` 当成两个答案，结果重复。
- 传 `i + 1` 就变成「每个数只能用一次」，那是第 40 题，不是本题。
- LeetCode 的签名是 `vector<int>& candidates`（非 const 引用），所以你可以直接在里面 `sort`，不用拷贝。
- 递归携带 `remain`（剩余目标）比携带 `sum`（已选和）少一次加法，也更容易写剪枝条件。

## 卡住了

先自己撑十分钟。还不行就回到对应 exercise 的 TIPS 重读一遍，需要的语法和思路都写在那里。仍然没有头绪，再去看 `_reference/`。

