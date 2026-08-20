# 543. Diameter of Binary Tree

- 难度 Easy | 分组 Binary Tree | 第 6 天第 4 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/diameter-of-binary-tree/

## 题意

返回二叉树的直径：任意两个节点之间最长路径的**边数**。这条路径不一定经过根节点。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_height_in_edges` | 以边计的高度：空树 -1、单点 0，`return 1 + max(leftH, rightH);` |
| `ex2_best_over_all_nodes` | 一次遍历里「返回一个量、同时记录另一个量」：递归返回高度，外部的 `best` 记录每个节点贡献的答案。练习用的量是 AVL 的平衡因子 |

本题 = ex2 的骨架，把记录的量从 `abs(leftH - rightH)` 换成 `leftH + rightH + 2`。

## 关键观察：在每个节点处「拐弯」

任何一条路径都有一个最高点（拐点）。设拐点为节点 x，则这条路径 = 从 x 往左下走的最长链 + 从 x 往右下走的最长链，边数正好是 `heightInEdges(x->left) + 1 + heightInEdges(x->right) + 1`。于是「所有路径的最大值」= 「每个节点作为拐点时的值的最大值」，一次遍历就能全部算出来，不必真的枚举路径。

递归**返回**的是高度（父节点要用），**记录**的是拐点值（答案要用）。两者不是同一个东西，混起来是这题唯一的坑。

## 操作步骤

1. 依次填 `exercises/` 下的 TODO，跑 `.\tools\run.ps1 543 ex1`（ex2 同理）。
2. 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 543 solution`。
3. 通过后把 `class Solution { ... };` 粘到 LeetCode 提交。

## 复杂度目标

时间 O(n)，每个节点一次。空间 O(h) 递归栈。

如果写成「对每个节点分别调用一次求高度」，那是 O(n²)（n ≤ 1e4 时约 1e8，链状树会很危险）。一次遍历顺手更新 `best` 才是正解。

## 易错点

- 直径按**边**数，不是节点数。用「空树高度 = -1」这套定义，拐点值就是 `leftH + rightH + 2`；如果你习惯「空树高度 = 0」（按节点计），那就是 `leftH + rightH`。两套定义都对，但别混用。
- `best` 要声明在递归外并 `[&]` 捕获；初值 0（单节点树的答案就是 0）。
- 递归 lambda 必须写返回类型：`function<int(TreeNode*)> height = [&](TreeNode* node) -> int { ... };`。少了 `-> int` 编译器无法推导正在定义中的自身类型。
- 别把局部变量命名成 `max`：`using namespace std;` 之下它会和 `std::max` 撞车，报错信息完全看不出根因。用 `leftH` / `rightH` / `best`。

## 卡住了

先自己撑十分钟。还不行就回到对应 exercise 的 TIPS 重读一遍，需要的语法和思路都写在那里。仍然没有头绪，再去看 `_reference/`。

