# 226. Invert Binary Tree

- 难度 Easy | 分组 Binary Tree | 第 5 天第 5 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/invert-binary-tree/

## 题意

给一棵二叉树的根节点，把它左右翻转（每个节点的左右子树互换），返回翻转后的根节点。空树返回空。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_swap_children` | 只交换一个节点的两个孩子指针：`swap(node->left, node->right);`，以及每个树函数都要写的 `nullptr` 守卫 |
| `ex2_touch_every_node` | 「就地改整棵树并把 root 还回去」的递归骨架：base case → 处理本节点 → 递归两个孩子 → `return root` |

本题 = ex2 的骨架，把「改 val」换成 ex1 的「换指针」。两行代码的事。

## 操作步骤

1. 按顺序打开 `exercises/` 里的文件，只填 `// TODO` 下面那段。文件顶部的 TIPS 就是你需要的全部语法。
2. 每写完一个就跑：`.\tools\run.ps1 226 ex1`（换成 ex2）。绿了再进下一个。
3. 两个 exercise 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 226 solution`。
4. 本地通过后，把 `class Solution { ... };` 整块（不要带下面的 `main`）粘到 LeetCode 提交。

## 复杂度目标

时间 O(n)，每个节点访问一次。额外空间 O(h)，h 是树高，即递归栈深度；最坏（链状树）O(n)。

## 易错点

- 交换的是**指针**，不是 val。交换 val 要递归到底再回来配对，麻烦得多且容易错。
- 先交换再递归、先递归再交换都对（前序、后序都行），但不能「先递归 left、再交换、再递归 right」——中间那次交换会让第二次递归走到已经换过位置的子树上，等于漏掉一整边。
- 返回值是 `TreeNode*` 且必须是**传进来的那个 root**，不是新建的树。
- 空树要返回 `nullptr`，别忘了入口守卫。

## 卡住了

先自己撑十分钟。别直接翻 `_reference/`。

