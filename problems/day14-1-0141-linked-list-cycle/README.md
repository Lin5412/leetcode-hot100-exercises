# 141. Linked List Cycle

- 难度 Easy | 分组 Linked Lists | 第 14 天第 1 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/linked-list-cycle/

## 题意

判断链表里有没有环。「有环」的意思是某个结点的 `next` 指回了前面出现过的结点，于是沿着 `next` 一直走永远走不到 `nullptr`。题目里的 `pos` 只是说明用的，**不会作为参数传进来**。Follow up 要求 O(1) 额外空间。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_make_cycle` | 环到底长什么样：把尾结点的 `next` 接到第 pos 个结点上。测试用例就是这么造出来的 |
| `ex2_fast_slow` | 快慢指针的走法和那个必须写对的循环条件 `while (fast != nullptr && fast->next != nullptr)` |

本题 = ex2 的循环里加一行 `if (slow == fast) return true;`。

## 为什么快慢指针一定会相遇

快指针每步比慢指针多走一个结点，所以两者的距离每步缩小 1。如果有环，两个指针最终都会进到环里，此时距离是一个有限值，每步减 1，必然在若干步内变成 0——也就是撞在同一个结点上。如果没有环，快指针会先走到链表末尾，循环因为条件不成立而退出。

这就是 Floyd 判圈算法。它的额外空间是两个指针，满足 Follow up。

## 另一种写法与它的代价

把走过的结点地址塞进 `unordered_set<ListNode*>`，走到一个已经在集合里的结点就说明有环。思路直白、也是 O(n) 时间，但额外空间 O(n)，拿不到 Follow up 的分。这里写快慢指针。

## 操作步骤

1. 依次填 `exercises/` 里的 TODO，跑 `.\tools\run.ps1 141 ex1`（ex2 同理）。
2. 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 141 solution`。
3. 通过后把 `class Solution { ... };` 整块粘到 LeetCode。

## 复杂度目标

时间 O(n)，额外空间 O(1)。

## 易错点

- 循环条件必须是 `fast != nullptr && fast->next != nullptr`，顺序不能反。fast 要走两步，所以它脚下和它前面那个结点都得存在；`&&` 短路保证不会对空指针取 `->next`。
- 比较的是**指针**：`slow == fast`。比 `slow->val == fast->val` 是错的，两个不同结点完全可以存同一个值。
- 判断要放在两个指针都移动**之后**。放在移动前，第一轮 `slow == fast == head` 直接返回 true，全部用例都说有环。
- 空链表、单结点无环链表要返回 `false`。上面的循环条件已经帮你挡住了。
- 本地测试里出现死循环，多半是你写了某种「走到 nullptr 为止」的循环。`check.h` 的 `listToVector` 有 10000 个结点的上限，所以断言本身不会挂死，但你自己写的辅助循环没有这层保护。

## 卡住了

顺带一提：#142（环形链表 II）要求返回入环的第一个结点，用的还是这两个指针，多一步数学推导。先把走法写熟。

