# 23. Merge k Sorted Lists

- 难度 **Hard** | 分组 Linked Lists | 第 13 天第 2 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/merge-k-sorted-lists/

## 题意

给一个数组 `lists`，里面是 k 条各自已经升序排好的链表的头指针，把它们合并成一条升序链表返回。数组可能是空的，里面的某一项也可能是空链表（`nullptr`）。

这是 Linked Lists 组两道 Hard 的第一道，但它其实是 #21 的直接推论：**你已经会合并两条了，那就反复两两合并**。真正的考点是别写成 O(k·N) 的傻办法。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_min_head_index` | 在 `vector<ListNode*>` 上扫描：数组里会混进 `nullptr`，以及「先记下标再比较」的写法 |
| `ex2_pairwise_round` | 一轮两两合并：`for (size_t i = 0; i < lists.size(); i += 2)`，奇数个时最后一项原样进位 |

本题 = ex2 的一轮，外面套一个 `while (cur.size() > 1)`，再加一个空数组特判。`mergeTwo`（就是 #21 的答案）已经在 `solution.cpp` 里给你写好了，直接调用。

## 为什么两两合并快，逐条累加慢

最容易想到的是「拿结果去和第 i 条合并」：

```
res = merge(res, lists[0]); res = merge(res, lists[1]); ...
```

第 i 次合并时 `res` 已经有大约 i·(N/k) 个结点，而它们每一次都要被重新扫一遍，总代价 O(k·N)。本题 k 最大 10⁴、总结点 10⁴，这个量级是 10⁸，会 TLE。

两两合并则是每一轮所有结点各被扫一次（O(N)），一轮过后链表条数减半，所以只有 log₂k 轮，总代价 O(N·log k)。同样的 `mergeTwo`，只是配对方式不同，差了三个数量级。

## 操作步骤

1. 依次填 `exercises/` 里的 TODO，跑 `.\tools\run.ps1 23 ex1`（ex2 同理）。
2. 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 23 solution`。
3. 通过后把 `class Solution { ... };` 整块粘到 LeetCode（`private:` 里的 `mergeTwo` 一起带上）。

## 复杂度目标

设 N 为总结点数、k 为链表条数。时间 O(N·log k)，额外空间 O(k)（每轮那个新的 `vector`），不算返回值。

## 易错点

- `lists` 为空数组时返回 `nullptr`。不特判的话最后 `cur[0]` 会越界。
- `lists` 里可以有 `nullptr`（题目的 example 3 就是 `[[]]`）。`mergeTwo(A, nullptr)` 会正确返回 A，所以两两合并这条路上不需要额外判空——但 ex1 那种逐个取头结点的写法必须判。
- 下标类型：`lists.size()` 是 `size_t`，循环变量也用 `size_t` 或者给 `size()` 加 `(int)`。混用会触发 `-Wall` 的 sign-compare 警告。
- 奇数条时最后一条没有配对，要原样放进下一轮，不能漏掉也不能合并两次。

## 另一条路：优先队列

把 k 个头结点丢进一个小顶堆，每次弹出最小的接到结果尾部，再把它的后继压回去。同样是 O(N·log k)。堆你在 #215、#347 用过了，这里唯一的新东西是「元素是指针，要自定义比较器」：

```cpp
auto cmp = [](ListNode* a, ListNode* b) { return a->val > b->val; };
priority_queue<ListNode*, vector<ListNode*>, decltype(cmp)> pq(cmp);
```

注意 `priority_queue` 默认是大顶堆，所以比较器要写 `>` 才得到小顶堆——这是反直觉的地方。参考解没走这条路（两两合并更不容易写错），但面试里说得出来是加分项，细节见 `_reference/notes.md`。

## 卡住了

这题的难点全在「怎么组织 k 条链」，`mergeTwo` 本身你已经会了。

