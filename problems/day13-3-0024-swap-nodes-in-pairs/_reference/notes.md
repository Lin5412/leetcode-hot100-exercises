# 24 参考解讲解

做完题再看。

## 整体思路

在链表头前面挂一个 dummy，用 `prev` 指向「当前这一对的前一个结点」。只要 `prev` 后面还有完整的两个结点，就把它们换个位置，然后把 `prev` 挪到刚换完那一对的末尾，继续下一对。

`prev` 的存在把「换头结点」和「换中间的一对」变成了同一件事，这是 dummy 在本题的作用——它不是用来建表的，是用来给头结点造一个前驱。

## 逐段说明

```cpp
ListNode dummy;
dummy.next = head;
ListNode* prev = &dummy;
```
dummy 挂在真链表前面。此后 `dummy.next` 永远是当前的真正头结点，函数最后返回它就对了。

```cpp
while (prev->next != nullptr && prev->next->next != nullptr) {
```
两个判断缺一不可，且顺序固定。`&&` 从左往右求值、短路，所以第二个判断只在 `prev->next` 非空时才执行。写反了，任何奇数长度的链表走到最后都会解引用空指针。

```cpp
ListNode* a = prev->next;
ListNode* b = a->next;
a->next = b->next;
b->next = a;
prev->next = b;
```
先把两个地址抓下来，再改三条指针。改的顺序按「谁被覆盖后还要用到谁」倒推：`b->next`（即 `rest`）在被 `b->next = a` 覆盖之前必须先交给 `a`，所以 `a->next = b->next;` 必须排在前面。

```cpp
prev = a;
```
最容易写错的一行。交换后 `a` 落到了这一对的第二个位置，它就是下一对的前驱。如果照抄「`prev = prev->next->next;`」——此刻 `prev->next` 是 `b`，`prev->next->next` 才是 `a`，结果碰巧也对；但一旦顺手写成交换前的语义就全乱了。直接写 `prev = a;`，意思明确。

```cpp
return dummy.next;
```
不能返回 `head`：`head` 现在是第二个结点。

## 递归写法

```cpp
ListNode* swapPairs(ListNode* head) {
    if (head == nullptr || head->next == nullptr) return head;
    ListNode* second = head->next;
    head->next = swapPairs(second->next);
    second->next = head;
    return second;
}
```
四行，可读性更好，思路是「换好前两个，剩下的交给自己」。代价是 O(n) 的递归栈。本题 n ≤ 100，两种都行；#25 的结点数到 5000，那时迭代版更稳。

## 复杂度

时间 O(n)：每个结点只在自己那一对里被处理一次。额外空间 O(1)（迭代版），递归版 O(n)。

## exercise 答案要点

- ex1：三条赋值 `a->next = b->next; b->next = a; prev->next = b;`，返回 `a`。返回值是下一轮的 `prev`。
- ex2：`ListNode dummy; dummy.next = head; ListNode* prev = &dummy;` 起手，循环条件写全两个判断，每轮 `prev = prev->next->next;`。这里没有改任何指针，所以这样跳是安全的；到了原题里因为指针已经被改过，跳法要换成 `prev = a;`。
