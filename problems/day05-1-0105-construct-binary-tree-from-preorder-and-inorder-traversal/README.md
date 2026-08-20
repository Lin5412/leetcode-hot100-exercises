# 105. Construct Binary Tree from Preorder and Inorder Traversal

- 难度 Medium | 分组 Binary Tree | 第 5 天第 1 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/construct-binary-tree-from-preorder-and-inorder-traversal/

## 题意

给同一棵二叉树的前序遍历 `preorder` 和中序遍历 `inorder`（所有值互不相同），把这棵树还原出来并返回根节点。

Binary Tree 组里第一道要你**造节点**的题，也是这一组最需要动脑的一题。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_slice_and_find` | 两个纯 vector 工具：用两个迭代器截子数组 `vector<int>(v.begin()+a, v.begin()+b)`，以及找一个值的下标 |
| `ex2_make_nodes` | `new TreeNode(val)` 造节点、`node->left = ...` 挂子树、`return nullptr` 表示空树 |
| `ex3_split_once` | 本题的核心观察：只做**一次**切分，把两组遍历切成左右子树的四段。不递归、不造节点 |

本题 = ex3 切一刀 + ex2 造一个节点 + 对切出来的两半递归。

## 核心观察

```
preorder = [ 根 | 左子树的前序 | 右子树的前序 ]
inorder  = [ 左子树的中序 | 根 | 右子树的中序 ]
```

`preorder[0]` 一定是根。拿它去 `inorder` 里找位置 k，k 左边就是左子树的全部节点，于是**左子树恰好有 k 个节点**——这个数字反过来告诉你 `preorder` 该在哪切。两边都切完，对左右两半原样再来一次。

## 操作步骤

1. 依次填 `exercises/` 下的 TODO，每个跑 `.\tools\run.ps1 105 ex1`（ex2、ex3 同理）。
2. 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 105 solution`。
3. 通过后把 `class Solution { ... };` 粘到 LeetCode 提交。

## 复杂度目标

参考解是「每层复制子数组」的写法：找根 O(n)，复制 O(n)，最坏（树退化成链）总共 O(n^2)。n ≤ 3000，这个量级完全跑得动，先写这个版本。

优化到 O(n) 的做法（预先建一张值到下标的哈希表，递归只传下标区间不复制数组）写在 `_reference/notes.md` 里，做完再看。

## 易错点

- **两个迭代器构造的是半开区间** `[begin+a, begin+b)`，长度是 `b - a`，`b` 是「最后一个要的元素的下一个」。#108 用的是闭区间，两种约定混用是下标题最常见的翻车点。
- 四个切点里最容易写错的是 `preRight` 的起点：是 `1 + k`（跳过根，再跳过左子树的 k 个），不是 `k` 也不是 `k + 1`。
- LeetCode 的签名是 `vector<int>&`（非 const 引用），**临时对象绑不上非 const 左值引用**。递归时必须先把切出来的子数组存进具名局部变量，再把变量传进去；直接把构造表达式写在实参位置编译不过。
- `new` 出来的节点不要 `delete`。返回给判题机的树由它接管，你一 delete 就是野指针。

## 卡住了

这题卡住很正常，撑十五分钟再说。别直接翻 `_reference/`。

