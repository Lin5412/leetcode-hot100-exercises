# 22. Generate Parentheses

- 难度 Medium | 分组 Backtracking | 第 1 天第 2 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/generate-parentheses/

## 题意

给定 n 对括号，生成所有合法（正确闭合）的括号串。返回顺序任意。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_valid_parens` | 用一个计数器判定括号串是否合法。目的是让你自己发现两条规则：计数不能变负、结尾必须归零 |
| `ex2_prune_rules` | 把上面两条规则改写成「还能不能放左括号 / 右括号」两个判断。这就是剪枝 |
| `ex3_two_branches` | 每层固定两个分支的回溯（不剪枝，先生成全部 2^len 个串） |

本题 = ex3 的骨架，把两个分支各自套上 ex2 的条件。这样非法串根本不会被生成出来，比「先生成再用 ex1 过滤」快指数级。

## 操作步骤

1. 依次填 `exercises/` 下的 TODO，每个跑 `.\tools\run.ps1 22 ex1`（ex2、ex3 同理）。
2. 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 22 solution`。
3. 通过后把 `class Solution { ... };` 粘到 LeetCode 提交。

## 复杂度目标

答案个数是第 n 个卡特兰数，约 4^n / (n^1.5)。时间 O(卡特兰数 · n)，额外空间 O(n)。n ≤ 8，随便写都够快。

## 易错点

- 递归的终止条件是 `cur.size() == 2 * n`，不是 `open == n`。写成后者会漏掉尾部还没补完的右括号。
- `cur.size()` 是 `size_t`（无符号），和 `2 * n` 比较会有 signed/unsigned 告警，转成 `(int)cur.size()` 即可。
- 两个分支各自需要配对的 `pop_back()`。少写一个，后面全乱。

## 卡住了

先自己撑十分钟。还不行就回到对应 exercise 的 TIPS 重读一遍，需要的语法和思路都写在那里。仍然没有头绪，再去看 `_reference/`。

