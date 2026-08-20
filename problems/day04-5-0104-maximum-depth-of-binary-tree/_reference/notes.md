# 104 参考解讲解

做完题再看。

## 整体思路

一棵非空树的深度 = 1 + 两棵子树深度的较大者。空树深度 0。写下来就没了：

```cpp
if (root == nullptr) return 0;
return 1 + max(maxDepth(root->left), maxDepth(root->right));
```

值得记住的不是这两行，而是它们的**形状**。Binary Tree 组的题几乎都是同一个模具：

```
if (root == nullptr) return <空树的中性值>;
<某种方式合并> f(root->left)、f(root->right)、root->val
```

换的只有两样东西：中性值，和合并方式。

| 题 | 中性值 | 合并 |
|---|---|---|
| 数节点个数 | 0 | `1 + left + right` |
| 求所有值之和 | 0 | `val + left + right` |
| 求最大值 | `INT_MIN` | `max(val, left, right)` |
| 最大深度 | 0 | `1 + max(left, right)` |

## 中性值为什么是这个

中性值的判据只有一条：**它必须不影响父节点的结果**。求和时 0 加上去什么都不改；取 max 时必须是输给一切的值，所以是 `INT_MIN` 而不是 0——如果对空树返回 0，一棵全是负数的树的最大值就会被错报成 0。这就是 ex2 单独存在的理由。

而深度这题回到了 0：空树的深度确实就是 0，且 `max(0, x)` 对任何非负的 x 都没有影响，两个判据同时满足。

## 不要手动判空孩子

常见的写法是这样：

```cpp
if (root->left == nullptr && root->right == nullptr) return 1;
if (root->left == nullptr) return 1 + maxDepth(root->right);
...
```

三个分支全对，但完全没必要。递归调用的第一行 `if (root == nullptr) return 0;` 已经把空孩子处理掉了。**让 base case 只出现在一个地方**，是树递归写得短的关键习惯。

## 复杂度

每个节点被访问一次，时间 O(n)。空间是递归栈 O(h)；平衡树 h = O(log n)，退化成链时 h = n。题目给的 n 上限是 10^4，链形输入下递归深度 10^4，在 LeetCode 的栈上没问题。

## exercise 答案要点

- ex1：`totalNodes` 是 `1 + 左 + 右`，`sumValues` 是 `root->val + 左 + 右`，两者空树都返回 0。
- ex2：`if (root == nullptr) return INT_MIN;`，然后 `best = root->val;` 再和左右两边各取一次 `max`。变量名用 `best` 不用 `max`。
