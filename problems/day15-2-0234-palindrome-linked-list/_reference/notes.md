# 234 参考解讲解

做完题再看。

## 整体思路

三步，每一步都是前面练过的零件：

1. 快慢指针找到前半段的最后一个结点，从它后面切开；
2. 把后半段用 206 的三指针翻转；
3. 两段并排比值。

## 逐段说明

```cpp
if (head == nullptr) return true;
```
题目保证至少一个结点，写这一句只是让 `head->next` 的读取无条件安全。

```cpp
ListNode* slow = head;
ListNode* fast = head->next;
while (fast != nullptr && fast->next != nullptr) {
    slow = slow->next;
    fast = fast->next->next;
}
```
链表这一批统一用这个走法：**慢指针在 head，快指针在 head 的下一个**。循环每轮慢走 1、快走 2，快指针走完时慢指针恰好停在前半段的最后一个结点上。

- `1 2 3 4` → slow 停在 2，后半段 `3 4`
- `1 2 3 4 5` → slow 停在 3，后半段 `4 5`（中间的 3 留在前半段）

条件为什么是 `fast != nullptr && fast->next != nullptr`：循环体里要读 `fast->next->next`，这两级都必须存在。C++ 的 `&&` 是短路求值，左边为假就不会去算右边，所以这两个条件的先后顺序也是必需的。

```cpp
ListNode* second = slow->next;
slow->next = nullptr;
```
先存后切。反过来写，`second` 拿到的就是 `nullptr`，后半段永远丢了。

```cpp
ListNode* prev = nullptr;
while (second != nullptr) { ... }
```
206 的三指针，原样搬过来，翻转结果在 `prev`。

```cpp
while (p != nullptr && q != nullptr) {
    if (p->val != q->val) return false;
    ...
}
return true;
```
两段可能差一个结点（奇数长度时前半段多一个，那个多出来的就是中点，不需要比），所以用 `&&` 停在短的那条上。

## 复杂度

时间 O(n)：找中点 n/2 步（快指针走 n 步）、翻转 n/2 步、比较 n/2 步。额外空间 O(1)，全程只有几个指针。

## 那个更省事但不合格的写法

```cpp
vector<int> v;
for (ListNode* p = head; p != nullptr; p = p->next) v.push_back(p->val);
for (int i = 0, j = (int)v.size() - 1; i < j; ++i, --j)
    if (v[i] != v[j]) return false;
return true;
```
三行就完了，也是 O(n) 时间，但额外空间 O(n)。题目的 Follow up 点名要 O(1)，面试里也一定会追问，所以正文写上面那版。

## 恢复原链表

题目没要求，但严格来说这个解法改坏了调用者的链表。要还原就在返回前把后半段再翻转回去、接回 `slow->next`。工业代码里该做，刷题时不做。

## exercise 答案要点

- ex1：`if (head == nullptr) return nullptr;` 之后就是上面那段快慢指针，返回 `slow->next`。单结点链表的 `fast` 一开始就是 `nullptr`，循环不进，返回 `nullptr`——这正是「整条链都是前半段」。
- ex2：`while (a != nullptr && b != nullptr) { if (a->val != b->val) return false; a = a->next; b = b->next; } return true;`。极性：`false` 在循环内部提前返回，`true` 在循环之后。
