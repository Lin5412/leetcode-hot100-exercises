# 138. Copy List with Random Pointer

- 难度 Medium | 分组 Linked Lists | 第 13 天第 5 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/copy-list-with-random-pointer/

## 题意

链表的每个结点除了 `next` 还有一个 `random`，指向链表里任意一个结点或者空。要求做一份**深拷贝**：新链表有 n 个全新的结点，值一一对应，`next` 和 `random` 的连接关系与原链表相同，且新链表里任何指针都不能指回原链表的结点。

## 特别注意：这题用的不是 ListNode

本题用 LeetCode 自己的 `Node` 类（多一个 `random` 字段），`tools/check.h` 里没有它，所以 `exercises/` 和 `solution.cpp` 的文件开头都自己定义了一份：

```cpp
class Node {
public:
    int val;
    Node* next;
    Node* random;
    Node(int v) : val(v), next(nullptr), random(nullptr) {}
};
```

**粘到 LeetCode 时不要带上这段定义**，LeetCode 那边已经有了，重复定义会直接编译错误。只粘 `class Solution { ... };` 那一块。

另外这个 `Node` 没有默认构造函数（只有 `Node(int)`），所以 dummy 要写成 `Node dummy(0);`，不能写 `Node dummy;`。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_random_indices` | 指针可以直接当 `unordered_map` 的键；以及为什么必须走两趟（`random` 可能指向后面还没处理到的结点） |
| `ex2_clone_chain` | 第一趟：`new Node(cur->val)` 造新结点、dummy + tail 串起来，同时把「原结点 → 新结点」记进 map |

本题 = ex2 的第一趟 + 一个三行的第二趟：再走一遍原链，`mapping.at(cur)->random = mapping.at(cur->random)`，`random` 为空的跳过。

## 为什么要两趟

一趟做不到。走到第一个结点时，它的 `random` 可能指向第五个结点，而第五个结点的副本还不存在。所以第一趟先把所有副本造出来并登记「谁是谁的副本」，第二趟才有东西可查。这个「先建索引再连线」的套路在图和链表的拷贝问题里通用。

## 操作步骤

1. 依次填 `exercises/` 里的 TODO，跑 `.\tools\run.ps1 138 ex1`（ex2 同理）。
2. 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 138 solution`。
3. 通过后只把 `class Solution { ... };` 粘到 LeetCode——不要 `Node` 的定义，也不要下面的测试辅助函数。

## 复杂度目标

时间 O(n)，两趟线性扫描。额外空间 O(n)，就是那张 map（不计返回的新链表）。

进阶解法可以把额外空间降到 O(1)：把副本结点交错插进原链（A → A' → B → B' → …），这样 `A'` 就在 `A` 后面，`A'->random = A->random->next` 直接可得，最后再把两条链拆开。官方 hints 里说的就是这个，写法见 `_reference/notes.md`，做完再看。

## 易错点

- `head` 为空要返回空，不能崩。
- `random` 为空的结点，副本的 `random` 也必须是空。用 `mapping[nullptr]` 去查虽然「碰巧」返回空指针，但它会往 map 里插一条 `nullptr` 记录，是不该有的副作用；显式判空更干净。
- 只拷 `next` 忘了 `random`，或者反过来只连 `random`：判题机会说 pointer mismatch。
- 副本的指针绝不能指向原链表的结点。这正是「先建 map，再用 map 查」能保证的事：查出来的一定是副本。
- `Node dummy(0);`——这个类没有默认构造函数。

## 卡住了

别直接翻 `_reference/`。

