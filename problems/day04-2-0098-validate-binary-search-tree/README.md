# 98. Validate Binary Search Tree

- 难度 Medium | 分组 Binary Tree | 第 4 天第 2 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/validate-binary-search-tree/

## 题意

判断一棵二叉树是不是合法的 BST：任一节点的**整个**左子树都严格小于它，**整个**右子树都严格大于它，且左右子树本身也是 BST。注意是严格，等于不算。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_local_check_trap` | 先把「只比较父子」的错解写出来，用一个反例看着它给出错误的 `true`。这是本题唯一的思维陷阱 |
| `ex2_bounded_range` | 把一个区间沿递归传下去的写法，以及为什么边界用 `long long` |
| `ex3_strictly_increasing` | 严格递增的判断。它 + 第 94 题的中序遍历 = 本题的另一个完整解法 |

本题 = ex2 的结构，把「区间原样传下去」改成「每层收窄」：往左走时上界变成当前节点值，往右走时下界变成当前节点值。

## 陷阱：BST 不是「局部有序」

```
    5
   / \
  4   6
     / \
    3   7
```

每个节点和它自己的孩子都合规（4 < 5，6 > 5，3 < 6，7 > 6），但 3 在 5 的右子树里而 3 < 5，所以这不是 BST。**一个节点要压过的不只是它的父亲，而是它头顶所有祖先**（每个祖先还要在正确的那一侧）。ex1 就是让你亲手写出这个错解并看它翻车。

正确的做法是给每个节点带一个开区间 `(lo, hi)`：根是 `(-∞, +∞)`，往左走把 `hi` 换成当前节点值，往右走把 `lo` 换成当前节点值。

## 操作步骤

1. 依次填 `exercises/` 下的 TODO，每个跑一次：`.\tools\run.ps1 98 ex1`（ex2、ex3 同理）。
2. 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 98 solution`。
3. 通过后把 `class Solution { ... };` 粘到 LeetCode 提交（`private:` 里的辅助函数一起带上）。

## 复杂度目标

时间 O(n)，额外空间 O(h) 递归栈。

## 易错点

- **区间边界必须用 `long long`，不能用 `int`**。题目允许节点值取到 `INT_MIN` 和 `INT_MAX`，用 `int` 的话「没有下界」这个含义没有值可以表示，遇到只有一个 `INT_MIN` 节点的树就会误判。`solution.cpp` 的测试里专门放了这个用例。
- 判断要严格：`node->val <= lo || node->val >= hi` 就出局。写成 `<` 和 `>` 会放过相等的情况。
- 往左递归传的是 `(lo, node->val)`，往右传的是 `(node->val, hi)`。两处写反或者传成同一个区间是常见错误。
- 布尔函数注意返回值极性：如果所有用例的结果都恰好相反，那不是算法错，是 `true`/`false` 写颠倒了。

## 卡住了

先自己撑十分钟。

