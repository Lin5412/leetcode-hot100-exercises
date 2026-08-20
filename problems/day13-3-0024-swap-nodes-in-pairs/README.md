# 24. Swap Nodes in Pairs

- 难度 Medium | 分组 Linked Lists | 第 13 天第 3 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/swap-nodes-in-pairs/

## 题意

把链表中每相邻两个结点交换位置：`[1,2,3,4]` 变成 `[2,1,4,3]`。结点数为奇数时最后一个保持原位。题目明确禁止交换 `val`——必须真的改指针。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_swap_one_pair` | 一对结点的三次赋值，以及赋值的先后顺序（先存地址，再改指针） |
| `ex2_walk_pairs` | dummy 当「头结点的前驱」，循环条件 `prev->next != nullptr && prev->next->next != nullptr`，每轮跳两步 |

本题 = ex2 的循环 + ex1 的循环体。

## 交换 val 为什么不行

`[1,2,3,4]` 换值确实也能得到 `[2,1,4,3]`，本题的判题机甚至可能看不出来。但题目写死了 "only nodes themselves may be changed"，而且真实场景里结点可能携带一大坨数据、只有指针是廉价的。更重要的是：#25 是本题的推广（k=2 就是本题），到那里换值就彻底不成立了。这里就按指针来写。

## 三次赋值，顺序不能乱

设 `prev -> a -> b -> rest`，目标 `prev -> b -> a -> rest`：

```
a->next = b->next;   // a 指向 rest
b->next = a;         // b 排在 a 前面
prev->next = b;      // prev 认领 b
```

前提是先把 `a` 和 `b` 两个地址抓进局部变量。一旦 `a->next` 被覆盖，`rest` 就再也找不到了——这是链表题的通用戒律：**动手前先把要用到的地址存下来**。

## 操作步骤

1. 依次填 `exercises/` 里的 TODO，跑 `.\tools\run.ps1 24 ex1`（ex2 同理）。
2. 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 24 solution`。
3. 通过后把 `class Solution { ... };` 整块粘到 LeetCode。

## 复杂度目标

时间 O(n)，每个结点只被处理一次。额外空间 O(1)：dummy、prev、a、b 四个变量，与 n 无关。递归写法也是 O(n) 时间，但额外空间是 O(n) 的调用栈。

## 易错点

- 交换完之后，下一轮的 `prev` 是**换到后面那个结点**（原来的 a），不是 `prev->next->next`。这两个在交换后指的不是一回事，写错会漏交换或死循环。
- 循环条件两个判断的顺序不能反：先 `prev->next != nullptr`，再 `prev->next->next != nullptr`。`&&` 短路求值保证了第二个判断不会踩空指针；反过来写，奇数长度的链表必崩。
- 返回值是 `dummy.next` 而不是原来的 `head`。头结点在第一次交换后就变成第二个结点了，还返回 `head` 会丢掉第一个结点。
- 空链表和单结点链表要原样返回，不能崩。有 dummy + 上面那个循环条件，这两种情况自动跳过循环。

## 卡住了

指针题不要靠脑内模拟。拿张纸画三个方框 `prev / a / b`，把箭头按你写的赋值顺序一条条改，改完看形状对不对。这比盯着代码想快得多。

