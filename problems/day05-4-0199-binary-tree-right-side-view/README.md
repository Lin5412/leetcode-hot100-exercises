# 199. Binary Tree Right Side View

- 难度 Medium | 分组 Binary Tree | 第 5 天第 4 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/binary-tree-right-side-view/

## 题意

站在树的右侧往左看，从上到下返回你能看到的节点值。等价说法：**每一层最右边的那个节点**，按层从上到下排列。空树返回 `[]`。

注意「最右边」是**这一层里最靠右的节点**，不是「一路沿 right 指针走下去」。第 4 题那样的例子里，某一层最右边的节点完全可能是别人的左孩子。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_nodes_per_depth` | 把 `depth` 一路传进递归，以及 `if (depth == (int)res.size()) res.push_back(...)` 这个「第一次到达这一层」的判据 |
| `ex2_right_first_preorder` | 把前序的两个递归调用换个顺序：先右后左 |

本题 = ex2 的访问顺序 + ex1 的判据。先右后左地走，每层第一个碰到的节点就是最右的那个，于是「第一次到达 depth」正好等价于「看到了这一层」，四行搞定。

## 操作步骤

1. 依次填 `exercises/` 下的 TODO，每个跑 `.\tools\run.ps1 199 ex1`（ex2 同理）。
2. 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 199 solution`。
3. 通过后把 `class Solution { ... };` 粘到 LeetCode 提交。

## 复杂度目标

每个节点访问一次，时间 O(n)。空间 O(h) 递归栈。

## 另一条路

第 102 题的 BFS 也能做：每层取 `level.back()` 就行，复杂度一样，一样 AC。两种都写一遍最好，DFS 的四行版本更值得记住，因为「第一次到达某深度」这个判据在树的题里反复出现。

## 易错点

- **先右后左**，别写反。写反了拿到的是左视图，症状是每个答案都错、而且恰好是那一层最左边的值——「失败的形状」直接告诉你哪行反了。
- `depth == (int)res.size()` 里的 `(int)` 不能省，`size()` 是无符号的，`-Wall` 会告警。
- 判据是 `==` 不是 `>=`，也不是 `res.size() < depth`。它成立的前提是 DFS 到达深度 d 之前，0 到 d-1 层必然都已经记过了，所以 `res.size()` 永远正好是「下一个还没记过的深度」。
- 根节点的深度传 0，和 `res` 的下标对齐。
- 空树返回 `[]`，递归入口的 `if (node == nullptr) return;` 已经包住了，不需要额外特判。

## 卡住了

别直接翻 `_reference/`。

