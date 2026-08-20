# 17. Letter Combinations of a Phone Number

- 难度 Medium | 分组 Backtracking | 第 1 天第 1 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/letter-combinations-of-a-phone-number/

## 题意

给一个只含数字 `2-9` 的字符串，按电话键盘的字母分布（2=abc，3=def，…，7=pqrs，8=tuv，9=wxyz），返回所有可能的字母组合。返回顺序任意。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_string_vector_api` | `string` 的 `push_back` / `pop_back`，`vector<string>` 的 `push_back`，范围 for。回溯的全部物理动作就这几个 |
| `ex2_digit_letters` | 数字到字母的映射：`unordered_map` 的写法，或者 `letters[digit - '2']` 这个字符转下标的惯用法 |
| `ex3_backtrack_groups` | 回溯骨架本身：`choose / explore / un-choose` 三段式，以及 C++ 里递归 lambda 的写法 |

做完 ex3 后，本题 = ex3 的骨架 + ex2 的映射 + 一个空串特判。

## 操作步骤

1. 按顺序打开 `exercises/` 里的文件，只填 `// TODO` 下面那段。文件顶部的 TIPS 就是你需要的全部语法。
2. 每写完一个就跑：`.\tools\run.ps1 17 ex1`（换成 ex2、ex3）。绿了再进下一个。
3. 三个 exercise 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 17 solution`。
4. 本地通过后，把 `class Solution { ... };` 整块（不要带下面的 `main`）粘到 LeetCode 提交。

## 复杂度目标

设 n 为 digits 长度，每个数字最多 4 个字母。时间 O(4^n · n)（n 是拼出每个答案的开销），额外空间 O(n) 递归栈。n ≤ 4，怎么写都跑得动。

## 易错点

- `digits` 为空串时必须返回 `[]`，不是 `[""]`。回溯的 base case 不加特判就会返回后者。
- `res.push_back(cur)` 存的是**副本**，所以后面 `cur.pop_back()` 不会破坏已存的答案。这是回溯能复用同一个 `cur` 的根本原因。

## 卡住了

先自己撑十分钟。别直接翻 `_reference/`。

