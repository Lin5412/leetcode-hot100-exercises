# 21 参考解讲解

做完题再看。

## 整体思路

两条链都已经有序，所以「下一个该输出谁」只需要看两个头结点哪个小。取走小的那个头结点，那条链的头往后挪一位，重复到某一条走完为止；剩下那条整体接到结果尾部。

全程不 `new` 任何结点，只是把已有结点重新接线，所以额外空间 O(1)。

## 逐段说明

```cpp
ListNode dummy;
ListNode* tail = &dummy;
```
哨兵。`dummy` 是栈上的对象（`val` 为 0，`next` 为空），它永远不是答案的一部分，存在的唯一目的是让「第一次接线」和「后面每次接线」写法相同。`tail` 始终指向结果链的最后一个结点，一开始就是 dummy 自己。

```cpp
while (list1 != nullptr && list2 != nullptr) {
    if (list1->val <= list2->val) {
        tail->next = list1;
        list1 = list1->next;
    } else {
        tail->next = list2;
        list2 = list2->next;
    }
    tail = tail->next;
}
```
循环条件要求两条都非空，因为只有这时才需要比较。注意 `tail = tail->next;` 提到了 if / else 外面——两个分支都要做这件事，写一次就好。

顺序也值得注意：先把结点挂到 `tail->next`，再把源指针 `list1` 往后挪。反过来写就找不到刚才那个结点了。

```cpp
tail->next = (list1 != nullptr) ? list1 : list2;
```
跳出循环时至少有一条已经为空。剩下的那条本身就是一条排好序的链表，直接整体挂上去，不需要再逐个搬。两条都空时这行把 `tail->next` 置成 `nullptr`，也是对的。

```cpp
return dummy.next;
```
真正的头结点。`dummy` 是对象，用 `.`；它是局部变量，函数结束自动销毁，不影响链上的任何真结点。

## 递归写法

本题的官方 tag 里有 recursion，写出来只有四行：

```cpp
if (list1 == nullptr) return list2;
if (list2 == nullptr) return list1;
if (list1->val <= list2->val) {
    list1->next = mergeTwoLists(list1->next, list2);
    return list1;
}
list2->next = mergeTwoLists(list1, list2->next);
return list2;
```

很漂亮，但递归深度是 m + n，本题 n ≤ 50 无所谓，换成 #23 那种一万个结点就有爆栈风险。迭代版才是应该形成肌肉记忆的那个。

## 复杂度

时间 O(m + n)，每个结点只被接线一次。额外空间 O(1)（迭代版）。递归版额外空间 O(m + n)，是调用栈。

## exercise 答案要点

- ex1：`tail->next = new ListNode(cur->val); tail = tail->next;` 两行就是一次尾插。最后一句 `return dummy.next;`——写成 `return dummy;` 会直接编译不过，因为类型不对。
- ex2：循环体里对 a、b 各做一遍「挂上去 → tail 前移 → 源指针前移」，跳出后 `tail->next = (a != nullptr) ? a : b;`。这一行就是本题最后那一行。
