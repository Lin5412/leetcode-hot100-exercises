# 142 参考解讲解

做完题再看。

## 整体思路

Floyd 判圈法（龟兔赛跑）分两个阶段：

1. 快慢指针跑，如果有环一定会相遇，记下相遇结点；
2. 一个指针放回 head，另一个留在相遇点，两个都每次走一步，相等的地方就是环的入口。

第一阶段就是 #141，第二阶段是本题新增的那一句结论。

## 逐段说明

```cpp
ListNode* slow = head;
ListNode* fast = head;
while (fast != nullptr && fast->next != nullptr) {
    slow = slow->next;
    fast = fast->next->next;
    if (slow == fast) { ... }
}
return nullptr;
```
两个指针都从 `head` 出发，所以判断必须放在移动**之后**：放在前面它们一开始就相等，函数对任何输入都会返回 `head`。循环正常结束（快指针撞到链尾）就意味着无环。

```cpp
ListNode* p = head;
while (p != slow) {
    p = p->next;
    slow = slow->next;
}
return p;
```
第二阶段。注意两个指针**都是每次一步**，`slow` 从相遇点继续，`p` 从头开始。

## 第二阶段为什么成立

记：

- `a` = head 到环入口的距离（无环部分的长度）；
- `L` = 环长；
- `b` = 从环入口沿前进方向到相遇点的距离，`0 <= b < L`。

**第一步：相遇时慢指针走了 `a + b` 步。**
慢指针走满 `a` 步进入环；此后快指针每走一轮就把两者的差距缩小 1，而进入环那一刻差距最多 `L - 1`，所以最多再走 `L - 1` 步就相遇。也就是说慢指针总步数不超过 `a + L - 1`，它在环里还没走满一圈，因此它的总步数正好是 `a + b`。

**第二步：列等式。**
快指针速度是慢指针的两倍，走了 `2(a + b)` 步。快指针也停在相遇点，所以它的步数同样是「`a` 步进环，再在环上绕若干整圈后停在偏移 `b` 处」：

```
2(a + b) = a + b + nL        （n 是快指针在环里多绕的圈数，n >= 1）
```

化简得：

```
a + b = nL
a = nL - b = (n - 1)L + (L - b)
```

**第三步：读懂这个等式。**
`L - b` 正是「从相遇点继续往前走到环入口」的距离。等式说：从 head 走 `a` 步到达入口；从相遇点走 `a` 步，等于先绕 `n - 1` 整圈（回到原地）再走 `L - b` 步，也落在入口。

两个指针每次各走一步，走了同样的 `a` 步，同时落在入口。这就是第二阶段的全部内容。顺带一提，`a` 可能是 0（整条链就是一个环），这时两个指针一开始就都在 head，循环一次不进，直接返回 head，仍然正确。

## 复杂度

时间 O(n)：第一阶段慢指针最多走 `a + L` 步，第二阶段最多走 `a` 步。额外空间 O(1)。

## 那个 O(n) 空间的写法

```cpp
unordered_set<ListNode*> seen;
while (head != nullptr) {
    if (seen.count(head)) return head;
    seen.insert(head);
    head = head->next;
}
return nullptr;
```
第一个被第二次看到的结点就是入口。四行、显然正确、能 AC，但空间 O(n)，正是 Follow up 想让你避开的。知道它存在就行。

## exercise 答案要点

- ex1：`while (fast != nullptr && fast->next != nullptr) { slow = slow->next; fast = fast->next->next; if (slow == fast) return slow; } return nullptr;`
- ex2：`do { p = p->next; ++steps; } while (p != start);`。用普通 `while` 不行，因为进入循环时 `p == start`，条件一开始就为假。`do-while` 的收尾分号别漏。
