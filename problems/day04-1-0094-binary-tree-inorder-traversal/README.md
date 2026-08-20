# 94. Binary Tree Inorder Traversal

- 难度 Easy | 分组 Binary Tree | 第 4 天第 1 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/binary-tree-inorder-traversal/

## 题意

给一棵二叉树的根，返回中序遍历（左子树 → 本节点 → 右子树）的值序列。

**这是你在这个题单里的第一道树题**，算法你早就会（CS225 讲过），真正要练的是 C++ 这一层：`TreeNode*` 怎么用、空指针怎么判、递归怎么往一个共享的 `vector` 里塞值。后面二十来道树题全部建立在这三件事上，所以这题的 exercise 值得认真做完，不要因为题目是 Easy 就跳。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_tree_recursion` | `TreeNode` 的字段与空指针基准情形，树上递归的固定骨架 |
| `ex2_collect_preorder` | 把结果收集进一个 `vector<int>&`：为什么必须传引用，以及辅助函数 / 递归 lambda 两种写法 |
| `ex3_stack_walk` | 显式用 `stack<TreeNode*>` 代替递归（本题的 follow-up），顺带练 `stack` 的 API |

本题 = ex2 的写法，把 `res.push_back` 从「进入节点时」挪到「左子树回来之后」。

## 关于 `TreeNode`

LeetCode 在编辑器里把这个定义注释掉了，本地的 `check.h` 已经替你定义好：

```cpp
struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
};
```

没有孩子就是空指针，空树就是空的根指针。测试里用到的 `buildTree({1, nullopt, 2, 3})` 和 `freeTree(root)` 是本地脚手架：前者按 LeetCode 的层序写法（`nullopt` 表示空位）造出一棵真的树，后者销毁它。提交到 LeetCode 时这两个都不要带。

## 操作步骤

1. 依次填 `exercises/` 下的 TODO，每个跑一次：`.\tools\run.ps1 94 ex1`（ex2、ex3 同理）。
2. 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 94 solution`。
3. 通过后把 `class Solution { ... };` 粘到 LeetCode 提交（`private:` 里的辅助函数一起带上）。

## 复杂度目标

时间 O(n)，每个节点访问一次；额外空间 O(h)（递归栈或显式栈，h 是树高，最坏 O(n)）。返回值本身不计入。

## 易错点

- 先判 `node == nullptr` 再碰 `node->val`。顺序反了就是解引用空指针，程序直接崩，不是断言失败。
- 辅助函数的形参必须写 `vector<int>& out`。漏掉 `&` 每层都在改自己的副本，最后返回空数组 —— 而且编译完全不报错。
- 前中后序的差别**只有一行的位置**：`push_back` 写在两次递归之前是前序，中间是中序，之后是后序。写完自己数一遍顺序对不对。
- 空树要返回 `[]`，不要在 `inorderTraversal` 里对 `root->val` 做任何操作。

## 卡住了

先自己撑十分钟。

