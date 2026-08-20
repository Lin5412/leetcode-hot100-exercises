# 148 参考解讲解

做完题再看。

## 整体思路

自顶向下归并排序。三个函数：`splitHalf` 切一刀，`mergeTwo` 合一次，`sortList` 递归。

## 逐段说明

```cpp
if (head == nullptr || head->next == nullptr) return head;
```
base case。`head->next == nullptr` 这一半是必需的：单结点链表如果继续往下走，`splitHalf` 会返回 `nullptr`，`sortList(head)` 又拿到同一个单结点链表，无限递归。数组版归并写 `if (l >= r) return;`，对应的就是这一句。

```cpp
ListNode* second = splitHalf(head);
ListNode* left = sortList(head);
ListNode* right = sortList(second);
return mergeTwo(left, right);
```
注意合并的是**递归的返回值**，不是 `head` 和 `second`。合并之后 `head` 很可能已经不是最小的那个结点了，它只是原来那半段里的某个结点。这是链表归并最常见的一处笔误。

```cpp
ListNode* slow = head;
ListNode* fast = head->next;
while (fast != nullptr && fast->next != nullptr) { ... }
ListNode* second = slow->next;
slow->next = nullptr;
```
快指针起点是 `head->next` 而不是 `head`，为的就是让长度为 2 的链切成 1 + 1。若快慢都从 `head` 出发，长度为 2 时 `slow` 会走到第二个结点，`slow->next` 是 `nullptr`，切出来是「整条 + 空」，`sortList` 立刻死递归。链表这一批统一用「慢在 `head`、快在 `head->next`」这一种走法，就是为了不用在每题重新推一遍边界。

```cpp
ListNode dummy;
ListNode* tail = &dummy;
...
tail->next = (a != nullptr) ? a : b;
return dummy.next;
```
dummy 是栈上的一个真实结点，作用是让「往结果末尾接一个」这个动作在第一次执行时也有地方可写，省掉「结果还是空的吗」这个分支。最后返回 `dummy.next`——`dummy` 是对象不是指针，所以用点号。

某一条走空之后，另一条剩下的整段直接挂上去：它本来就有序，也一定都不小于已经接进去的东西。

## 复杂度

时间 O(n log n)：递归树 log n 层，每层的 `splitHalf` + `mergeTwo` 加起来是 O(n)。

额外空间 O(log n)：递归栈的深度。合并本身没有额外分配（结点是复用的）。

## Follow up 的 O(1) 空间怎么做

自底向上归并。不递归，改成按块长 `width = 1, 2, 4, 8, ...` 一轮轮扫：

1. 先数出链表总长 n；
2. 外层 `for (int width = 1; width < n; width *= 2)`；
3. 内层从头开始，每次切出两段长度 `width` 的子链，合并，把结果接到一个 dummy 引出的结果链尾部，然后继续处理剩下的部分；
4. 一轮结束后 `head = dummy.next`，进入下一轮。

正确性和自顶向下完全一样（同样是 log n 轮、每轮 O(n)），但没有递归栈，只有几个指针，空间 O(1)。代价是切子链和接尾部的指针操作很容易写错，代码大约是递归版的两倍长。面试里能说清这个思路通常就够了。

顺便说一句：还有一种「把值全倒进 `vector`，`sort` 一遍，再写回链表」的写法，时间也是 O(n log n) 且能 AC，但空间 O(n)，而且完全绕开了这道题想考的东西。

## exercise 答案要点

- ex1：`if (head == nullptr) return nullptr;` → 快慢指针 → `ListNode* second = slow->next; slow->next = nullptr; return second;`。单结点时 `fast` 一开始就是 `nullptr`，循环不进，`second` 是 `nullptr`，前半段保持整条——正是要的行为。
- ex2：dummy head 循环比较，`a->val <= b->val` 用 `<=` 保证稳定，最后 `tail->next = (a != nullptr) ? a : b;` 收尾，返回 `dummy.next`。
