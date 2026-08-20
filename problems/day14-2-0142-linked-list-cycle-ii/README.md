# 142. Linked List Cycle II

- 难度 Medium | 分组 Linked Lists | 第 14 天第 2 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/linked-list-cycle-ii/

> 链表这一批的建议顺序：**#206 → #234 → #160 → #142 → #148 → #146**。本题接着 #141 往下做。

## 题意

给单链表的头结点，如果链表有环，返回**环的入口结点**；没有环返回 `nullptr`。不允许修改链表。

`pos` 只是题目用来描述测试数据的，函数拿不到它。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_meet_in_cycle` | #141 的快慢指针，返回值从 `true` 换成「它们相遇在哪个结点」。先走再比，别先比再走 |
| `ex2_cycle_length` | `do { ... } while (cond);` 这个循环形状。从环上任一结点出发数一圈回来的步数 |

本题 = ex1 拿到相遇点 → 再补一段「一个指针回到 head，两个指针都每次走一步，相等处即入口」。

## 第二阶段那个结论

设 head 到入口的距离为 a，入口到相遇点（沿环前进方向）的距离为 b，环长为 L。相遇时可以证明 **a 和「相遇点再往前走到入口的距离」相差整数圈**，于是：

```cpp
ListNode* p = head;
while (p != slow) { p = p->next; slow = slow->next; }
return p;   // 入口
```

推导写在 `_reference/notes.md` 里，做完再看。**先把它当成一个背下来的结论用，题目做完再回头看证明**——这是这一类结论正常的学习顺序，不必先证明再动手。

## 操作步骤

1. 依次填 `exercises/` 下的 TODO，每个跑 `.\tools\run.ps1 142 ex1`（ex2 同理）。
2. 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 142 solution`。
3. 通过后把 `class Solution { ... };` 粘到 LeetCode 提交。

## 复杂度目标

时间 O(n)，额外空间 O(1)。

`unordered_set<ListNode*>` 边走边记，第一个重复出现的结点就是入口——这也是 O(n) 时间但 O(n) 空间，是题目 Follow up 明确想让你避开的写法。

## 易错点

- 循环条件必须是 `fast != nullptr && fast->next != nullptr`，因为循环体要读 `fast->next->next`。
- **先走后比**。如果在第一次移动之前就检查 `slow == fast`，它们都还在 `head`，函数会对任何输入都返回 `head`。
- 比较的是指针不是值：`slow == fast` 比地址。
- 第二阶段两个指针**都走一步**。写成快指针继续走两步是最常见的错。
- 本地测试里千万别对带环链表调用 `freeList`，会走不完。`listToVector` 有 10000 结点上限，不会挂死，但 `freeList` 没有。
- 单结点自环（`head->next == head`）要能过。

## 卡住了

别直接翻 `_reference/`。

