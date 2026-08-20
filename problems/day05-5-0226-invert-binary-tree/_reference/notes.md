# 226 参考解讲解

做完题再看。

## 整体思路

翻转 = 每个节点把两个孩子指针对调。谁先谁后无所谓，只要保证每个节点恰好被处理一次。于是就是最朴素的一次全树遍历。

## 逐段说明

```cpp
if (root == nullptr) return nullptr;
```
入口守卫。空树本身合法（题目样例三就是 `[]`），而且它同时充当递归的 base case，所以下面的递归调用不需要在调用前判空。

```cpp
swap(root->left, root->right);
```
`std::swap` 对任意两个同类型左值都能用，这里两个都是 `TreeNode*`。手写三行 `TreeNode* keep = ...` 完全等价。注意换的是指针，整棵子树跟着指针一起被"搬"过去，代价是 O(1)。

```cpp
invertTree(root->left);
invertTree(root->right);
return root;
```
交换发生在递归之前（前序）。写成后序也对：

```cpp
invertTree(root->left);
invertTree(root->right);
swap(root->left, root->right);
```

唯一错的写法是把 swap 夹在两次递归中间——`swap` 之后 `root->right` 已经是原来的左子树，第二次递归会重复处理它，右子树反而没人管。

返回值忽略也可以（`invertTree(root->left);` 单独成一句），因为修改是通过指针就地完成的，返回 root 只是为了满足题目签名。

## 复杂度

时间 O(n)：每个节点一次访问，节点内的工作是 O(1)。空间 O(h) 递归栈，h 为树高，平衡时 O(log n)，链状时 O(n)。

## 另一种写法：BFS

用队列层序遍历，出队时交换孩子再把非空孩子入队，同样 O(n)，空间是队列的 O(宽度)。递归版更短，本题没有必要换。

## exercise 答案要点

- ex1：`if (node == nullptr) return nullptr; swap(node->left, node->right); return node;`
- ex2：`if (root == nullptr) return nullptr; root->val += delta; addToAll(root->left, delta); addToAll(root->right, delta); return root;`
