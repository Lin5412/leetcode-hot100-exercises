# 19 参考解讲解

做完题再看。

## 整体思路

两件事各自解决：

1. **怎么找到倒数第 n 个**：单链表不能倒着走，但两根相隔 n 的指针一起走，前面那根到头时，后面那根就在倒数第 n 个上。
2. **怎么删**：删除需要待删结点的**前驱**，所以真正要找的是「倒数第 n+1 个」。再加上被删的可能就是头结点（此时前驱不存在），于是引入哨兵。

把两件事合起来，只要让双指针**都从哨兵出发**，第 1 步找到的自然就是前驱，两个问题一次性对齐。

## 逐段说明

```cpp
ListNode dummy(0, head);
ListNode* fast = &dummy;
for (int i = 0; i < n; ++i) fast = fast->next;
ListNode* prev = &dummy;
```
`ListNode dummy(0, head);` 用的是两参构造函数（值、后继），于是 `dummy` 成了 `head` 的前驱，链表里每个结点都有前驱了。

两根指针都从 `&dummy` 起步、相隔 n。因为起点比 `head` 多退了一格，`prev` 最终会停在「倒数第 n 个的前一个」而不是「倒数第 n 个」—— 这就是从哨兵出发换来的那一格偏移。题目保证 `n <= 长度`，所以这个 for 循环不会走出界，不需要判空。

```cpp
while (fast->next != nullptr) {
    fast = fast->next;
    prev = prev->next;
}
```
循环条件是 `fast->next != nullptr` 而不是 `fast != nullptr`：让 `fast` 停在**最后一个结点**上，`prev` 就比「倒数第 n 个」少走一步。这里差一位就全错，`[1], n = 1` 是最好的自查用例：`fast` 走 1 步到达 `head`，`head->next` 已经是 `nullptr`，循环一次都不进，`prev` 还在哨兵上，删掉的正是 `head`。

```cpp
ListNode* victim = prev->next;
prev->next = victim->next;
delete victim;
return dummy.next;
```
先把 `victim->next` 读出来接到 `prev` 上，再释放 `victim`。顺序反了就是读已释放内存。最后从哨兵读回头结点 —— 头结点可能刚刚被删了，`head` 已经不可信。

## 复杂度

时间 O(L)：`fast` 从头走到尾一趟，`prev` 走的是它的一段。额外空间 O(1)。

## 另一种写法（两趟）

```cpp
int len = 0;
for (ListNode* cur = head; cur != nullptr; cur = cur->next) ++len;
ListNode dummy(0, head);
ListNode* prev = &dummy;
for (int i = 0; i < len - n; ++i) prev = prev->next;
...
```
先数长度，再走 `len - n` 步。同样 O(L)，更好想也更难写错，面试里说出来是合格答案，但 follow up 问的就是能不能省掉这一趟。两种都要会写。

## exercise 答案要点

- ex1：`ListNode dummy(0, head); ListNode* prev = &dummy;` 走 `index` 步，然后摘链三行、`return dummy.next;`。用例 `{7}, index = 0` 检查删头结点，`{1,2,3,4}, index = 3` 检查删尾结点。
- ex2：`fast` 先走 n 步（这一步里要判 `fast == nullptr` 才能对「链表比 n 短」返回 -1），然后 `slow` 从 `head` 起，两根同步走到 `fast == nullptr`。注意这个 exercise 里 `fast` 走到 `nullptr`（因为要的是倒数第 n 个本身），而参考解里 `fast` 停在最后一个结点（因为要的是它的前驱）—— 同一个技巧，差一格，取决于你要停在哪。
