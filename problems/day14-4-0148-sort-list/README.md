# 148. Sort List

- 难度 Medium | 分组 Linked Lists | 第 14 天第 4 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/sort-list/

## 题意

把单链表按值升序排好，返回排好序的头结点。空链表返回 `nullptr`。

## 为什么是归并排序

链表不能随机访问，所以快排的「取中位数当 pivot」「双向往中间夹」都做不了；堆排要下标；插入排序是 O(n²)。归并排序恰好只需要两件链表很擅长的事：**从中间切开**、**把两条有序链拼起来**。这两件事你都已经会了——后者就是 #21。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_split_half` | 用快慢指针把链表**物理切断**成两条独立的链，返回后半段的头。数组切分靠下标，链表必须真的把 `next` 置空 |
| `ex2_merge_two_sorted` | 合并两条有序链（#21 重做一遍）。dummy head + tail 指针 |

`solution.cpp` 里三个函数都要你写：`sortList` 本身，加上 `splitHalf` 和 `mergeTwo` 两个私有辅助函数（就是 ex1 和 ex2 原样搬过去）。递归骨架只有四行：

```
链表长度 <= 1  ->  已经有序，直接返回
切成两半
两半各自递归排序
合并两个结果并返回
```

## 操作步骤

1. 依次填 `exercises/` 下的 TODO，每个跑 `.\tools\run.ps1 148 ex1`（ex2 同理）。
2. 全绿后写 `solution.cpp` 里的**三个** TODO，跑 `.\tools\run.ps1 148 solution`。
3. 通过后把 `class Solution { ... };` 整块（连 `private:` 里的两个辅助函数一起）粘到 LeetCode 提交。

## 复杂度目标

时间 O(n log n)：log n 层，每层合并共 O(n)。额外空间 O(log n)——不是 O(1)，因为递归栈有 log n 层。

题目的 Follow up 要求 O(1) 空间，做法（自底向上归并）写在 `_reference/notes.md` 里，做完再看。先把递归版写对。

## 易错点

- **base case 必须包含「只剩一个结点」**：`if (head == nullptr || head->next == nullptr) return head;`。只判空链表的话，单结点会被切成「它自己 + 空」然后无限递归到爆栈。
- 切开的时候先存 `slow->next` 再置 `nullptr`，顺序反了后半段就丢了。
- 切完之后要在**两个** `sortList` 的返回值上做合并，而不是在原来的 `head` 和 `second` 上。递归返回的头结点通常已经不是你传进去的那个了。
- 合并要复用原结点，不要 `new` 新结点、也不要来回拷值。
- 排序是稳定的更好：比较写 `a->val <= b->val`（取等时先接 a）。

## 卡住了

别直接翻 `_reference/`。

