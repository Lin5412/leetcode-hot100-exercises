# 101. Symmetric Tree

- 难度 Easy | 分组 Binary Tree | 第 4 天第 3 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/symmetric-tree/

## 题意

判断一棵二叉树是否关于自己的中轴左右对称（是自己的镜像）。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_same_tree` | 一次递归同时走**两棵**树：两个 `TreeNode*` 参数，以及三个基准情形的正确顺序 |
| `ex2_pair_stack` | 同一件事的迭代写法，顺带认识 `pair`（`.first` / `.second`）和 `stack<pair<...>>` |

本题 = ex1 的函数，把两个递归调用交叉过来。想清楚 a 的哪个孩子该和 b 的哪个孩子比，这题就做完了。

## 关键：对称 = 左右两棵子树互为镜像

不要盯着「整棵树」想。把根的左子树叫 a、右子树叫 b，问题变成「a 和 b 是否互为镜像」，而这是个能自我递归的问题：

```
mirror(a, b) = a、b 都空                      -> true
             = 只有一个空                      -> false
             = a->val != b->val                -> false
             = mirror(a->left,  b->right)
               && mirror(a->right, b->left)
```

最后两行的**交叉**就是「镜像」和「相同」的全部区别（ex1 里是不交叉的版本）。

## 操作步骤

1. 依次填 `exercises/` 下的 TODO，每个跑一次：`.\tools\run.ps1 101 ex1`（ex2 同理）。
2. 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 101 solution`。
3. 通过后把 `class Solution { ... };` 粘到 LeetCode 提交（`private:` 里的辅助函数一起带上）。

## 复杂度目标

时间 O(n)，额外空间 O(h) 递归栈。

## 易错点

- 三个基准情形的顺序不能乱：先「都空」，再「恰好一个空」，最后才碰 `a->val`。顺序反了会解引用空指针。
- 「恰好一个空」用 `||`，「都空」用 `&&`。这两个写反会让所有含空指针的用例集体出错。
- 递归必须交叉：`(a->left, b->right)` 和 `(a->right, b->left)`。不交叉的话你写的是「两棵子树相同」，两个方向都会错：对称的 `{1,2,2,3,4,4,3}` 被判成 `false`，不对称的 `{1,2,2,null,3,null,3}` 反而被判成 `true`。
- `isSymmetric` 的入口只对 `root == nullptr` 做一次判断，然后就把 `root->left` 和 `root->right` 交给辅助函数。别在入口里比较 `root` 和自己。

## 卡住了

先自己撑十分钟。

