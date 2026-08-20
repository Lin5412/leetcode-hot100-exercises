# 160 参考解讲解

做完题再看。

## 整体思路

相交之后两条链完全重合，所以「相交起点」到链尾的距离对两条链是一样的。只要先把两个指针调到**距离链尾一样远**的位置，再同步前进，第一次相等的地方就是答案。

调整方法：数出两条链的长度，让长的那条先走掉差值。

## 逐段说明

```cpp
int lenA = 0;
for (ListNode* p = headA; p != nullptr; p = p->next) ++lenA;
```
计数用的是自己的局部指针 `p`，`headA` 本身不动——后面还要从头开始走一遍。变量名避开 `count`：`using namespace std;` 之下 `count` 是 `std::count`，一旦漏写类型，报错会变成一句关于重载解析的话，看不出真正原因。

```cpp
while (lenA > lenB) { pa = pa->next; --lenA; }
while (lenB > lenA) { pb = pb->next; --lenB; }
```
两个 `while` 只会有一个真正执行。写成两个独立循环比先算 `abs(lenA - lenB)` 再判断谁长要短。

```cpp
while (pa != pb) { pa = pa->next; pb = pb->next; }
return pa;
```
这个循环为什么一定停：

- 若相交，对齐之后两个指针到链尾距离相同，会同时到达相交起点；
- 若不相交，对齐之后两条剩余长度相同，两个指针会同时变成 `nullptr`，`pa != pb` 不再成立，返回 `nullptr`——这正是要求的返回值。

所以不需要任何「没找到」的特判。

## 复杂度

时间 O(m + n)：两趟计数，最多两趟同步走。额外空间 O(1)。

## 另一种写法（面试常见的「双指针换轨」）

```cpp
ListNode* pa = headA;
ListNode* pb = headB;
while (pa != pb) {
    pa = (pa == nullptr) ? headB : pa->next;
    pb = (pb == nullptr) ? headA : pb->next;
}
return pa;
```
每个指针走完自己的链就跳到对方的链头继续。两个指针各自走过的总长度都是 m+n，所以一定在同一时刻到达相交点；不相交时它们会在第二轮同时变成 `nullptr` 而退出。代码更短，但正确性没有长度对齐那版直观，而且必须用 `pa == nullptr` 而不是 `pa->next == nullptr` 来触发换轨，否则不相交的情况会死循环。会写就行，考场上写哪个都行。

## exercise 答案要点

- ex1：`listLength` 是一个普通的计数走法；`skipNodes` 里改的是形参 `head`，那是调用者指针的副本，改它完全安全。`while (k > 0 && head != nullptr)` 的第二个条件保证走过头时返回 `nullptr` 而不是崩。
- ex2：先挡掉任一为空的情况（空链表没有尾结点，不可能与谁相交），然后 `while (a->next != nullptr) a = a->next;` 各走到尾，最后 `return a == b;`。注意断言里那组「值都是 1、2，但结点不同」的用例，它就是为了让 `a->val == b->val` 这种写法立刻露出来。
