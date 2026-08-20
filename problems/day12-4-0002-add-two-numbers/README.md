# 2. Add Two Numbers

- 难度 Medium | 分组 Linked Lists | 第 12 天第 4 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/add-two-numbers/

## 题意

两个非空链表分别表示两个非负整数，数字**逆序存放**（个位在链表头），每个结点存一位。把两数相加，结果同样以逆序链表返回。

```
l1 = [2,4,3]  ->  342
l2 = [5,6,4]  ->  465
                  807  ->  [7,0,8]
```

逆序存放不是刁难，恰恰是方便：链表只能从头往后走，而竖式加法的进位也正好是从个位往高位传，两个方向一致，从头到尾走一遍就行。

## 这是你的第一道链表题

结点类型就是 LeetCode 在每道链表题顶部注释掉的那个 `struct ListNode`，`tools/check.h` 已经替你定义好了，还附带四个测试用的辅助函数：

```cpp
ListNode* head = buildList({1, 2, 3});   // 造一条链表
listToVector(head)                       // 读回 vector<int>{1, 2, 3}
nodeAt(head, 2)                          // 第 2 个结点（从 0 数）
freeList(head)                           // 全部 delete 掉
```

**断言一律写成 `EXPECT_EQ(listToVector(结果), vector<int>({...}))`**，不要直接对返回的指针解引用 —— 占位实现返回的是 `nullptr`，解引用会直接崩，而 `listToVector(nullptr)` 只是得到一个空 vector，你能看到正常的 FAIL。

| exercise | 练的关键点 |
|---|---|
| `ex1_list_walk` | 遍历：`while (cur != nullptr) { ...; cur = cur->next; }`，`->` 的用法，空链表和走到尾的判断 |
| `ex2_dummy_head_build` | **哨兵结点（dummy head）**：`ListNode dummy; ListNode* tail = &dummy;` 边走边 `tail->next = new ListNode(x); tail = tail->next;`，最后 `return dummy.next;` |
| `ex3_digit_carry` | 进位加法本身（纯数组，不涉及链表）：`total % 10` 留下、`total / 10` 进位，以及那个必须同时容纳「两串长度不等」「最后还有进位」的循环条件 |

本题 = ex2 的建表骨架 + ex3 的进位循环，两个走针和进位写进同一个 `while` 条件里。

## 操作步骤

1. 依次填 `exercises/` 下的 TODO，每个跑 `.\tools\run.ps1 2 ex1`（ex2、ex3 同理）。
2. 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 2 solution`。
3. 通过后把 `class Solution { ... };` 粘到 LeetCode 提交（不要带 `main`，也不要动 LeetCode 编辑器顶部注释掉的 `struct ListNode`）。

## 复杂度目标

时间 O(max(m, n))，额外空间 O(1)（返回的结果链表不计）。走一遍就够，不要先把链表转成数字再算 —— 100 位十进制数远远超出 `long long`。

## 易错点

- **循环条件必须是三项**：`l1 != nullptr || l2 != nullptr || carry != 0`。少了 `carry != 0`，`[9,9] + [1]` 会丢掉最高位的 1；用 `&&` 会在短的那条链表走完时提前结束。
- 哨兵是**对象**不是指针：`ListNode dummy;` 用 `dummy.next` 取成员（点号），`tail` 是指针用 `tail->next`（箭头）。`&dummy` 是取地址，别对它 `delete`。
- 两条链表长度可以不同，短的那条走完之后要按 0 参与加法，而不是停下来。
- 结果的最高位可能多出一位（`5 + 5 = [0,1]`），这正是 `carry != 0` 那一项在管的事。

## 卡住了

别直接翻 `_reference/`。

