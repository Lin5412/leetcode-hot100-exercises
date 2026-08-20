# 19. Remove Nth Node From End of List

- 难度 Medium | 分组 Linked Lists | 第 12 天第 5 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/remove-nth-node-from-end-of-list/

## 题意

删除链表中**倒数第 n 个**结点，返回删除后的头结点。`n` 一定合法（`1 <= n <= 链表长度`）。原题的 follow up 问能不能只遍历一趟。

```
[1,2,3,4,5], n = 2  ->  [1,2,3,5]
[1], n = 1          ->  []
```

## 关键点与对应 exercise

链表删除有两个机械难点，一个 exercise 管一个：

| exercise | 练的关键点 |
|---|---|
| `ex1_remove_at_index` | **指针必须停在待删结点的前一个**（单链表回不去），以及**哨兵结点**让「删头结点」不再是特例：`ListNode dummy(0, head); ListNode* prev = &dummy; ... return dummy.next;` |
| `ex2_gap_pointers` | **相隔固定距离的双指针**：先让 `fast` 走 n 步，然后两根一起走，`fast` 落地时 `slow` 正好在倒数第 n 个 |

本题 = 把两者拼起来：双指针都从**哨兵**出发（而不是从 `head`），`fast` 先走 n 步，再一起走到 `fast->next == nullptr`，此时 `prev` 停在待删结点的前一个，按 ex1 的三行摘掉它。

差一位的问题（gap 取 n 还是 n+1、循环条件写 `fast != nullptr` 还是 `fast->next != nullptr`）留给你自己对齐，`[1], n = 1` 和 `[1,2], n = 2` 这两个用例专门卡这个。

## 操作步骤

1. 依次填 `exercises/` 下的 TODO，每个跑 `.\tools\run.ps1 19 ex1`（ex2 同理）。
2. 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 19 solution`。
3. 通过后把 `class Solution { ... };` 粘到 LeetCode 提交。

## 复杂度目标

时间 O(L)（L 为链表长度）**且只遍历一趟**，额外空间 O(1)。

先数长度、再走到第 `L - n` 个的两趟写法同样是 O(L)，也能 AC，但既然 follow up 问了，就直接写一趟的版本。

## 易错点

- **删头结点**（`n == 链表长度`）是最容易漏的情况。用哨兵就不需要任何特判；不用哨兵就得写一个 `if (n == length) return head->next;`。
- **必须先取出 `victim->next`，再 `delete victim`**。删掉之后再读它的字段是未定义行为。
- `return dummy.next;`，不要 `return head;` —— `head` 可能正是被删掉的那个。
- 摘链只是 `prev->next = victim->next;` 一行；`delete victim;` 是 C++ 的良好习惯，LeetCode 不检查，但既然是你 `new` 之外拿到的堆结点，删掉是对的。
- 单链表拿不到前驱，所以所有删除类操作的遍历都要**停在前一个**。这条会在后面的链表题里反复出现。

## 卡住了

别直接翻 `_reference/`。

