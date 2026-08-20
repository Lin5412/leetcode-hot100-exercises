# 234. Palindrome Linked List

- 难度 Easy | 分组 Linked Lists | 第 15 天第 2 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/palindrome-linked-list/

> 先做 **206**。本题的中间一步就是调用它。

## 题意

判断单链表是不是回文（正着读和倒着读一样）。返回 `true` / `false`。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_second_half` | 快慢指针找中点：`slow = head; fast = head->next;`，循环结束时 `slow` 是前半段最后一个结点，后半段从 `slow->next` 开始 |
| `ex2_compare_values` | 两条链并排比值：`while (a && b)` 停在短的那条上；返回值极性别写反 |

本题 = ex1 找到切点 → 把后半段用 206 的三指针翻转 → ex2 比较两段。

## 为什么可以只比一半

回文的定义是「第 i 个和倒数第 i 个相等」。把后半段翻转以后，后半段的第 1 个正好是原来的倒数第 1 个，第 2 个是倒数第 2 个……于是两段并排走一遍就够了。

奇数长度时中间那个结点不需要比（它自己和自己对称），所以本题采用的切法把它留在前半段，比较循环在短的那条（后半段）走完时自然停下。

## 操作步骤

1. 依次填 `exercises/` 下的 TODO，每个跑 `.\tools\run.ps1 234 ex1`（ex2 同理）。
2. 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 234 solution`。
3. 通过后把 `class Solution { ... };` 粘到 LeetCode 提交。

## 复杂度目标

时间 O(n)：找中点一趟、翻转半趟、比较半趟。额外空间 O(1)。

如果你先写 `vector<int> v = listToVector(head)` 再左右双指针，那是 O(n) 空间的版本，能 AC 但没拿到这题该拿的东西。写完 O(1) 的再说。

## 易错点

- 切之前先把 `slow->next` 存下来，再 `slow->next = nullptr`。顺序反了后半段就丢了。
- 比较循环的条件是 `p != nullptr && q != nullptr`，不是 `p != nullptr`。前半段可能比后半段长一个。
- 布尔极性：**循环里发现不等就立刻 `return false`，循环正常走完才 `return true`**。如果你的结果每个用例都恰好相反，就是这两个写反了。
- 本题会破坏原链表（切断 + 翻转）。LeetCode 不检查这一点，但 `solution.cpp` 的 `main` 里每个用例都用新建的链表，别在同一条链上判两次。

## 卡住了

别直接翻 `_reference/`。

