# 160. Intersection of Two Linked Lists

- 难度 Easy | 分组 Linked Lists | 第 14 天第 5 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/intersection-of-two-linked-lists/

## 题意

给两条单链表的头结点，返回它们**开始相交的那个结点**；不相交返回 `nullptr`。

「相交」指的是两条链共用同一个结点对象（同一块内存），不是「值相等」。所以两条各自独立的 `[1,2]` 不算相交。相交之后两条链完全重合，因此相交部分一定是两条链共同的后缀。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_length_and_skip` | 两个基本动作：数长度、从头跳过 k 个结点。别把计数器叫 `count`，也别把跳跃函数叫 `advance` 或 `forward`（都撞 `std`） |
| `ex2_shared_tail` | `a == b` 比的是**地址**。顺带练一个完整的相交判定：两条链是不是结束在同一个结点上 |

本题 = ex1 量出两条链的长度差 → 让长的那条先走完差值 → 两条并排走，第一次 `pa == pb` 就是答案。

## 为什么对齐之后并排走就行

设相交部分长 c，两条链的前缀分别是 a 和 b，则长度分别是 a+c 和 b+c。让长的一条先走 |a−b| 步，两个指针到链尾的距离就相等了。此后它们同步前进，会在同一时刻进入相交部分的第一个结点——那正是答案。

不相交的情况自动正确：两个指针会在同一时刻双双走到 `nullptr`，循环条件 `pa != pb` 不再成立，返回的 `pa` 就是 `nullptr`。

## 操作步骤

1. 依次填 `exercises/` 下的 TODO，每个跑 `.\tools\run.ps1 160 ex1`（ex2 同理）。
2. 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 160 solution`。
3. 通过后把 `class Solution { ... };` 粘到 LeetCode 提交。

## 复杂度目标

时间 O(m + n)，额外空间 O(1)。

用 `unordered_set<ListNode*>` 把 A 的结点全存进去再扫 B 也能 AC，时间同样 O(m+n)，但空间 O(m)。不写那版。

## 易错点

- 比较一定是 `pa != pb`（指针），写成 `pa->val != pb->val` 会在两条链恰好有相同值时提前返回错误答案，还会在 `nullptr` 上崩溃。
- 循环里两个指针**都要走**。只走一个就成了死循环或者永远不相等。
- 不要修改链表结构，题目明确要求返回后两条链保持原样。
- 相交结点可能就是某条链的头结点（一条链整个是另一条的后缀），别在代码里假设至少要走一步。

## 卡住了

别直接翻 `_reference/`。

