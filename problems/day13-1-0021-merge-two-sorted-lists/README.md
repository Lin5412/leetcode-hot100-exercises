# 21. Merge Two Sorted Lists

- 难度 Easy | 分组 Linked Lists | 第 13 天第 1 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/merge-two-sorted-lists/

## 题意

给两条已经升序排好的链表 `list1` 和 `list2`，把它们合并成一条升序链表并返回新的头结点。题目明确要求「splicing together the nodes」——用原来的结点接线，不要 `new` 出一堆新结点。

## Linked Lists 组共 14 题

指针、`new/delete` 你在 CS225 都写过，所以这里不讲原理，只练套路。链表题的固定招式一共就四个，这一组全部覆盖：

| 招式 | 出现在 |
|---|---|
| dummy head 哨兵结点 | #21、#24、#25、#138 |
| 三指针翻转 prev / cur / nxt | #25 |
| 快慢指针 | #141 |
| 先数长度再动手 | #25 |

第一题就把最常用的 dummy head 练熟，后面五题会一直用。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_dummy_head_append` | dummy head + tail 指针：`ListNode dummy; ListNode* tail = &dummy;`，尾插两行搞定，最后 `return dummy.next` |
| `ex2_splice_alternate` | 搬运已有结点而不是新建，以及「剩下那半条整体挂上去」的一行收尾 |

本题 = ex2 的骨架，把「轮流取」换成「取小的那个」。

## 为什么一定要 dummy

不用 dummy 的话，你得先比较两个头结点决定 `head` 是谁，再进循环，循环里还要维护 `tail`。这个「第一次特殊」的分支是链表题最常见的 bug 源。dummy 是一个栈上的假结点，它的 `next` 就是真正的头，于是第一次追加和后面所有次追加长得一模一样。它是局部对象，函数返回时自动销毁，不需要 `delete`。

## 操作步骤

1. 按顺序填 `exercises/` 里的 TODO，每个跑一次：`.\tools\run.ps1 21 ex1`（ex2 同理）。
2. 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 21 solution`。
3. 通过后把 `class Solution { ... };` 整块（不要带 `main`）粘到 LeetCode 提交。

## 复杂度目标

时间 O(m + n)，两条链各扫一遍。额外空间 O(1)：只有 dummy 和 tail 两个变量，一个结点都没新建。如果你写成了「把值收进 vector 再排序再建表」，那是 O((m+n)log(m+n)) 加 O(m+n) 空间，能过但不是本题要的东西。

## 易错点

- `dummy` 是对象不是指针：写 `dummy.next`，不是 `dummy->next`；传给 `tail` 时要取地址 `&dummy`。
- 循环条件是 `while (list1 != nullptr && list2 != nullptr)`，两个都在才有得比。任一条走完就跳出，把剩下的整体接上。
- 剩余部分**不要**继续循环搬运，一行 `tail->next = (list1 != nullptr) ? list1 : list2;` 就够——它本身已经是一条排好序的链。
- 比较用 `<=` 而不是 `<` 只影响相等元素的先后，本题两种都能 AC，但保持 `<=` 是稳定合并的习惯。
- 两条都空时必须返回 `nullptr`。有 dummy 的写法天然满足：`dummy.next` 本来就是空。

## 卡住了

别直接翻 `_reference/`。

