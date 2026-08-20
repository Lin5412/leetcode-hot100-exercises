# 20. Valid Parentheses

- 难度 Easy | 分组 Stack | 第 17 天第 1 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/valid-parentheses/

## 题意

给一个只含 `()[]{}` 六种字符的字符串，判断括号是否合法：同类型配对、顺序正确、每个右括号都有对应的左括号。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_stack_api` | `std::stack` 的 API：`push` / `pop` / `top` / `empty` / `size`。重点是 `pop()` 返回 void，读和删是两句话 |
| `ex2_one_type_counter` | 只有一种括号时用计数器就够，以及"计数器为负"和"结束时非零"这两种失败方式。**为什么三种括号必须上栈**，答案在这个 exercise 的注释里 |

本题 = ex2 的两种失败方式，把计数器换成 ex1 的 `stack<char>`。

## 这是 Stack 分组的入口题

栈你在 CS225 亲手实现过，所以这里没有新概念，要建立的是判据：**什么时候该想到栈**。这道题给出的信号是「后开的必须先闭」——严格的后进先出嵌套关系。#84、#155、#394 都是这个信号的变体：

- #84：后进的柱子先被结算 → 单调栈
- #155：pop 时要恢复到上一个状态 → 辅助栈
- #394：内层 `[` 先闭合 → 双栈

## 操作步骤

1. 依次填 `exercises/` 下的 TODO，每个跑 `.\tools\run.ps1 20 ex1`（ex2 同理）。
2. 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 20 solution`。
3. 通过后把 `class Solution { ... };` 整块（不要带下面的 `main`）粘到 LeetCode 提交。

## 复杂度目标

时间 O(n)，空间 O(n)（全是左括号时栈里存满 n 个）。

## 易错点

- `st.pop()` **返回 void**。`char c = st.pop();` 编译不过。要先 `char c = st.top();` 再 `st.pop();`
- 遇到右括号时，**先判 `st.empty()` 再 `st.top()`**。对空栈调 `top()` 是未定义行为，不抛异常，可能不崩、直接给你一个垃圾值。
- 循环结束后必须返回 `st.empty()`，不能直接 `return true`：`"((("` 走完循环一次错都没报，但它不合法。
- `"([)]"` 必须是 false。这是判断你有没有真的检查配对类型的用例——只数总数是过不了的。

## 卡住了

这题是 Easy，先自己撑十分钟。

