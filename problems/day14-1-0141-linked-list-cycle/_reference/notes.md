# 141 参考解讲解

做完题再看。

## 整体思路

Floyd 判圈：两个指针从头出发，慢的每次走一步，快的每次走两步。有环则必然相遇，无环则快指针先走到尽头，循环退出。额外空间只有两个指针。

## 逐段说明

```cpp
ListNode* slow = head;
ListNode* fast = head;
```
同一起点。也可以让 `fast` 从 `head->next` 起步（那样第一轮就不会假相遇），但要先判 `head` 非空，反而多一个特判。同起点 + 移动后再比较是更省事的写法。

```cpp
while (fast != nullptr && fast->next != nullptr) {
```
本题唯一容易写崩的地方。`fast` 要连走两步，所以它当前所在的结点和下一个结点都必须存在。`&&` 从左往右求值并短路，第二个判断只在第一个为真时执行，因此不会对空指针取成员。两个判断互换位置，任何偶数长度的无环链表都会崩。

`slow` 不需要判空：它永远落在 `fast` 走过的路上，`fast` 能站住的地方它一定能站住。

```cpp
    slow = slow->next;
    fast = fast->next->next;
    if (slow == fast) return true;
```
先移动，再比较。反过来先比较的话，第一轮两者都在 `head`，任何链表都会被判成有环。

比较的是指针值（地址），不是 `val`。链表里可以有很多个 `val` 相同的结点，只有地址相同才说明踩到了同一个结点。

```cpp
return false;
```
循环因为 `fast` 走到头而退出，说明这条链有终点，没有环。

## 为什么一定会相遇，而且不会错过

进入环之后，设快指针在慢指针前方距离 d（沿环的方向）。每走一步，快比慢多走一个结点，d 减 1。d 是有限的非负整数，所以有限步后必然为 0，也就是撞上。

「会不会跨过去正好错开」是常见的疑问：不会，因为差值每次只减 1，减到 0 时就是相遇，不会从 1 直接跳到 -1。这也是为什么快指针只能走两步——走三步的话差值每次减 2，就真有可能跨过去（要靠环长的奇偶性讨论才行）。

## 另一种写法

```cpp
unordered_set<ListNode*> seen;
while (head != nullptr) {
    if (seen.count(head) > 0) return true;
    seen.insert(head);
    head = head->next;
}
return false;
```
指针当哈希键，见过就说明成环。时间同样 O(n)，但额外空间 O(n)，拿不到 Follow up。思路上它和 #138 用 map 记录结点是同一种直觉，值得对照着记。

## 复杂度

时间 O(n)：无环时快指针走 n/2 步；有环时进入环后追及步数不超过环长，总步数仍是 O(n)。额外空间 O(1)。

## exercise 答案要点

- ex1：`if (pos < 0) return;` → 先 `nodeAt(head, pos)` 拿到目标 → 再 `while (tail->next != nullptr) tail = tail->next;` 走到尾 → `tail->next = target;`。顺序反了就是在一条已经成环的链上找尾巴，走不出来。
- ex2：`while (fast != nullptr && fast->next != nullptr) { slow = slow->next; fast = fast->next->next; }`，返回 `slow`。偶数长度停在后一个中点，是因为循环多进了一轮。
