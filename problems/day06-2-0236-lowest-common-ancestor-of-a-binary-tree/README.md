# 236. Lowest Common Ancestor of a Binary Tree

- 难度 Medium | 分组 Binary Tree | 第 6 天第 2 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/lowest-common-ancestor-of-a-binary-tree/

## 题意

给一棵普通二叉树（**不是** BST）和树中的两个节点 p、q，返回它们最近的公共祖先，即同时以 p 和 q 为后代、且深度最大的那个节点。**一个节点算它自己的后代**，所以当 p 是 q 的祖先时答案就是 p。题目保证 p、q 都在树里且 `p != q`，节点值互不相同。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_subtree_contains` | 「这棵子树里有没有那个节点」的递归，以及**按指针身份比较**（`root == target`）而不是按值比较 |
| `ex2_report_a_pointer_upwards` | 把 bool 换成指针往上报：找到就 `return node`，没找到就 `return nullptr`，父节点转发孩子的结果 |

本题 = ex2 的骨架加一条规则：**左右两边都报回非空，说明 p、q 分别在两侧，那当前节点就是答案**。

## 递归返回值的含义（本题唯一的难点）

`lowestCommonAncestor(node, p, q)` 的返回值读作：

- `nullptr`：以 node 为根的子树里 p、q 一个都没有；
- `p` 或 `q` 本身：这棵子树里只找到了这一个；
- 其他节点 x：p、q 都在这棵子树里，且 x 就是它们的 LCA。

三种情况用同一个 `TreeNode*` 表达，是这道题看着短却难想的原因。带着这三条读参考解就顺了。

## 操作步骤

1. 依次填 `exercises/` 下的 TODO，跑 `.\tools\run.ps1 236 ex1`（ex2 同理）。
2. 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 236 solution`。
3. 通过后把 `class Solution { ... };` 粘到 LeetCode 提交。

## 复杂度目标

时间 O(n)，每个节点恰好被访问一次。空间 O(h) 递归栈。

注意：不要写成「对每个节点调用 contains(p) 和 contains(q)」那种嵌套递归，那是 O(n²)，本题 n 到 1e5 会超时。ex1 只是用来练递归形状的，不是解法。

## 易错点

- 比的是**指针**不是值。虽然本题值互不相同、按值比也能过，但 `p`、`q` 给的是指针，按指针比才是题意，也更快（少一次解引用）。
- base case 必须是 `root == nullptr || root == p || root == q`。碰到 p 就立刻返回、不再往下找 q，正是「一个节点算自己的后代」这条规则的实现。
- 两个递归调用要**都执行**再判断，不能像 ex2 那样左边找到就提前 return——那样右边有没有另一个目标就不知道了。
- 返回类型是 `TreeNode*`，别返回 val。

## 卡住了

这题想不出来很正常，先把上面「返回值的含义」三条读两遍。

