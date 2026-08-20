# 25 参考解讲解

做完题再看。

## 整体思路

三件事分开做：

1. `hasAtLeast(node, k)`：从 `node` 起还有没有 k 个结点。够才翻。
2. `reverseFirstK(node, k)`：翻转前 k 个，返回新头，并把新尾接回第 k+1 个结点。
3. 主循环：用 `prevTail` 记住「当前这一段的前驱」，翻完一段就把 `prevTail->next` 指向新头，然后 `prevTail` 前移到这一段的尾巴。

拆开之后每一步都短，合起来就是整题。

## 逐段说明

```cpp
ListNode dummy;
dummy.next = head;
ListNode* prevTail = &dummy;
```
第一段的前驱不存在，dummy 把它造出来，于是第一段和后面所有段的处理逻辑相同。返回 `dummy.next` 时头结点已经被改成了第一段翻转后的新头。

```cpp
while (hasAtLeast(prevTail->next, k)) {
```
每一轮先问「后面还够 k 个吗」。不够就跳出，剩下的那截原样留着——这正是题目要求的。

```cpp
ListNode* blockTail = prevTail->next;
```
关键的一行。此刻 `prevTail->next` 是这一段翻转**前**的段首；翻转之后它会变成这一段的**段尾**。先存下来，翻完直接用。

```cpp
prevTail->next = reverseFirstK(blockTail, k);
prevTail = blockTail;
```
`reverseFirstK` 返回新头，挂到前驱后面；然后 `prevTail` 挪到这一段的尾巴（也就是刚才存下的 `blockTail`），准备处理下一段。

```cpp
bool hasAtLeast(ListNode* node, int k) {
    for (int i = 0; i < k; ++i) {
        if (node == nullptr) return false;
        node = node->next;
    }
    return true;
}
```
最多走 k 步就有答案，不需要数完整条链的长度。形参 `node` 是调用者指针的副本，在这里怎么挪都不影响外面。

```cpp
ListNode* reverseFirstK(ListNode* node, int k) {
    ListNode* prev = nullptr;
    ListNode* cur = node;
    for (int i = 0; i < k; ++i) {
        ListNode* nxt = cur->next;
        cur->next = prev;
        prev = cur;
        cur = nxt;
    }
    node->next = cur;
    return prev;
}
```
循环体和整条翻转一模一样，只是把 `while (cur != nullptr)` 换成了跑 k 次。跑完时：`prev` 是这一段的新头，`cur` 停在第 k+1 个结点（这一段外面的第一个），而 `node`（传进来的段首）已经成了这一段的尾。所以 `node->next = cur;` 就把这一段重新缝回了后面的链。

## 复杂度

时间 O(n)。表面上每一段被扫了两遍（一遍数够不够，一遍翻），常数是 2，仍然线性。额外空间 O(1)：只有几个指针，满足题目的 Follow up。

递归写法（每段翻完之后 `head->next = reverseKGroup(cur, k)`）代码更短，但递归深度是 n/k，n 到 5000、k=1 时就是 5000 层，栈上比较危险。迭代版是这题的标准答案。

## 常见错法

- 先数出总长度 `len`，再算 `len / k` 组——能过，但多扫一遍链，而且改完指针后再想按下标定位会非常难受。逐段现问现翻更简单。
- 翻完一段忘了接回去：结果只剩第一段。
- `prevTail` 前移写成了 `prevTail = prevTail->next;`——那是新的段首而不是段尾，下一轮会从错误的位置开始翻。

## exercise 答案要点

- ex1：`nxt = cur->next; cur->next = prev; prev = cur; cur = nxt;` 四行循环体，返回 `prev`。
- ex2：`for` 里判空再前进，跑满 k 次返回 `true`。
- ex3：ex1 的循环体跑 k 次，收尾 `node->next = cur; return prev;`。这两行是本题真正的技术含量所在。
