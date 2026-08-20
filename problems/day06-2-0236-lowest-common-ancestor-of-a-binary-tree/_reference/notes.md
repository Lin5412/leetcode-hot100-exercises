# 236 参考解讲解

做完题再看。

## 整体思路

一次后序遍历。每个节点向左右子树各问一句「你那边有 p 或 q 吗」，然后按两边的回答决定自己往上报什么。

返回值的三种含义（README 里也写了，这里再确认一次）：`nullptr` = 子树里什么都没有；`p` 或 `q` = 只找到这一个；其他节点 = 两个都在，且它是 LCA。

## 逐段说明

```cpp
if (root == nullptr || root == p || root == q) return root;
```
三合一的 base case。空树返回空；碰到 p 就返回 p 且**不再往下看**——因为如果 q 在 p 的子树里，答案本来就是 p；如果 q 不在，那 q 一定在别的分支，由更上层的节点来配对。这一步是「节点是自己的后代」这条规则的全部实现。

```cpp
TreeNode* fromLeft = lowestCommonAncestor(root->left, p, q);
TreeNode* fromRight = lowestCommonAncestor(root->right, p, q);
```
两边都必须问。写成「左边非空就直接返回」会漏掉右边是否也有目标，答案会偏浅。

```cpp
if (fromLeft != nullptr && fromRight != nullptr) return root;
```
两边各报回一个非空，说明 p 和 q 分居左右两棵子树，能同时罩住它们的最深节点就是当前这个。整道题的核心只有这一行。

```cpp
if (fromLeft != nullptr) return fromLeft;
return fromRight;
```
只有一边有东西，就把它原样往上转发。转发的可能是 p/q 本身（还没配对上），也可能是更深处已经确定的 LCA（这时它会一路被转发到根）。两种情况不需要区分，这正是这个写法优雅的地方。

## 为什么每个节点只被访问一次

因为整个过程就是一次普通的后序遍历，没有嵌套的第二层递归。时间 O(n)，空间 O(h) 递归栈。n 到 1e5，链状树时递归深度也到 1e5，C++ 默认栈能扛住；如果面试官追问，可以答「改成迭代 + 显式栈，或者先用一次遍历记录每个节点的 parent 指针，再从 p、q 各自往上跳」。

## 另一种解法：记录路径

先 DFS 求出 root 到 p 和 root 到 q 的两条路径（各存成 `vector<TreeNode*>`），然后从头开始比，最后一个相同的节点就是 LCA。思路直白、好调试，代价是两次遍历加两个数组，时间同样 O(n)、空间 O(h)。想不起来上面那个写法时，这个是稳妥的退路。

## exercise 答案要点

- ex1：`if (!root) return false; if (root == target) return true; return contains(root->left, target) || contains(root->right, target);`
- ex2：本节点先判，再左、再右，`fromLeft` 非空就转发。这就是解法去掉「两边都非空」那一行的样子。
