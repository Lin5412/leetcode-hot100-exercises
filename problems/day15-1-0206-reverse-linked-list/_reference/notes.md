# 206 参考解讲解

做完题再看。

## 整体思路

链表翻转就是把每个结点的 `next` 反向。难点全在「反向之后怎么继续往下走」——一旦 `cur->next` 被改掉，原来的后继就没有任何指针指向它了。所以必须先把后继存起来。

三个指针各司其职：`prev` 是已翻转部分的头，`cur` 是待处理的结点，`nxt` 是临时保管的后继。

## 逐段说明

```cpp
ListNode* prev = nullptr;
ListNode* cur = head;
```
`prev` 初始为 `nullptr`，这一个初值同时干了两件事：它是「已翻转部分为空」的表示，也正好让原来的头结点在翻转后 `next == nullptr`，成为新的尾。所以空链表和单结点链表都不需要特判。

```cpp
while (cur != nullptr) {
    ListNode* nxt = cur->next;
    cur->next = prev;
    prev = cur;
    cur = nxt;
}
```
四行的顺序是唯一的：

1. `nxt = cur->next` —— 唯一的一次机会，必须在改指针之前。
2. `cur->next = prev` —— 这是真正的翻转动作。
3. `prev = cur` —— 已翻转部分的头换成刚处理完的结点。
4. `cur = nxt` —— 用第 1 步存下来的后继继续。

把 2 和 1 交换，`cur->next` 已经指向 `prev`，第 1 步存下来的就是 `prev`，整条链会缩成两个结点来回打转。

```cpp
return prev;
```
循环结束时 `cur == nullptr`，`prev` 停在原来的最后一个结点上，那就是新头。返回 `cur` 或 `head` 都是常见的手误：前者永远返回空，后者返回的是新的尾结点（值对，但后面只有一个 `nullptr`）。

## 复杂度

时间 O(n)，每个结点被访问一次。额外空间 O(1)，只有三个指针，与链表长度无关。

## 递归写法（题目 Follow up 的另一半）

```cpp
ListNode* reverseList(ListNode* head) {
    if (head == nullptr || head->next == nullptr) return head;
    ListNode* newHead = reverseList(head->next);
    head->next->next = head;
    head->next = nullptr;
    return newHead;
}
```
读法：先假设 `head->next` 之后的部分已经翻转好了，`newHead` 是那一段的新头，而 `head->next` 现在是那一段的**尾**。于是 `head->next->next = head` 把自己接到那个尾后面，再把自己的 `next` 清空。递归深度是 n，所以额外空间 O(n) 栈——n ≤ 5000 能过，但比迭代版差，面试里写迭代版。

## exercise 答案要点

- ex1：`ListNode* node = new ListNode(x); node->next = head; head = node;`，顺序不能反。这就是翻转的原子动作，只不过结点是新造的。
- ex2：`for (int i = (int)nodes.size() - 1; i > 0; --i) nodes[i]->next = nodes[i - 1];`，然后 `nodes.front()->next = nullptr;`（漏掉这一句就成环），返回 `nodes.back()`。空 vector 要先挡掉，`front()` / `back()` 在空容器上是未定义行为。
