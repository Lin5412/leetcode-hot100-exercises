# 206. Reverse Linked List

- 难度 Easy | 分组 Linked Lists | 第 15 天第 1 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/reverse-linked-list/

> 链表这一批的建议顺序：**#206 → #234 → #160 → #142 → #148 → #146**。本题是这一批的地基，#234 和 #148 都要用到它，#146 最难，放最后。

## 题意

给单链表的头结点，把链表整个翻转，返回新的头结点。空链表返回 `nullptr`。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_build_by_prepending` | 「新结点插到最前面」这两行：`node->next = head; head = node;`。翻转的全部思想就在这里 |
| `ex2_relink_reversed` | 把所有结点指针收进 `vector` 再倒着接一遍。O(n) 额外空间的写法，用来确认「改链表 = 给 `next` 赋值」这件事没有别的内容 |

`solution.cpp` 要你写的是第三种：**原地三指针**，O(1) 额外空间。它和 ex1 是同一个动作——把当前结点摘下来插到已翻转部分的最前面——只是不再 `new`。

## 操作步骤

1. 按顺序填 `exercises/` 里的 TODO，每写完一个跑 `.\tools\run.ps1 206 ex1`（ex2 同理）。
2. 两个 exercise 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 206 solution`。
3. 通过后把 `class Solution { ... };` 整块（不要带下面的 `main`）粘到 LeetCode 提交。

## 复杂度目标

时间 O(n)，一趟。额外空间 O(1)——`solution.cpp` 要的是这一版，ex2 那种 O(n) 的不算过关。

## 易错点

- 三指针的顺序只有一种是对的：**先存 `next`，再改 `cur->next`，最后挪两个指针**。先改 `cur->next` 就再也找不到后面的结点了。
- 返回的是 `prev` 不是 `cur`。循环结束时 `cur == nullptr`，`prev` 才是原来的尾结点，也就是新的头。
- 空链表要能过：`prev` 初始化成 `nullptr`，循环一次都不进，直接返回 `nullptr`，这一步天然正确，不需要特判。

## 卡住了

别直接翻 `_reference/`。

