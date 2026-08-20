# 437 参考解讲解

做完题再看。

## 整体思路

把「任意起点的向下路径」拆成两个独立的问题：

1. 固定起点：从节点 x 出发向下、和为 target 的路径有几条？→ 一次以 x 为根的递归。
2. 起点不固定：对每个节点各问一次问题 1，把答案加起来。

两个问题各自是一个干净的递归，叠在一起就是解法。这种「外层遍历 + 内层子过程」的结构在树题里很常见，值得单独记住。

## 逐段说明

```cpp
int pathSum(TreeNode* root, int targetSum) {
    if (root == nullptr) return 0;
    return countFrom(root, targetSum) + pathSum(root->left, targetSum) +
           pathSum(root->right, targetSum);
}
```
外层。注意它对 `targetSum` 一动不动地往下传：换了起点，要凑的目标还是原来那个。真正做减法的是内层。

```cpp
int countFrom(TreeNode* node, long long remaining) {
    if (node == nullptr) return 0;
    long long rest = remaining - node->val;
    int total = (rest == 0) ? 1 : 0;
    total += countFrom(node->left, rest);
    total += countFrom(node->right, rest);
    return total;
}
```
内层。带着「还差多少」往下走，比带着「已经攒了多少」再和 target 比要少一个参数。`rest == 0` 记一条之后**不 return**，因为后面可能出现 `+5, -5` 这样的组合让和再次归零。

`long long` 不是保险起见：`targetSum` 最大 1000，节点值最小 -1e9，1000 层全是 -1e9 的话 `remaining` 会涨到 1e12 量级，`int` 早就绕圈了。`rest` 也必须是 `long long`，否则 `long long` 减出来的结果又被截回 32 位。返回的**条数**用 `int` 没问题，最多 C(1000,2) 量级。

## 复杂度

外层 O(n) 个节点，内层对每个节点扫它的子树，合计 O(n·h)：平衡树 O(n log n)，链状树 O(n²)。n ≤ 1000，最坏 1e6 次操作，毫秒级。

## 进阶：O(n) 的前缀和解法

沿着当前根到当前节点的这条链维护前缀和 `sum`，并用一个哈希表记录这条链上每个前缀和出现过几次。若存在若干个更早的位置其前缀和等于 `sum - target`，那么每一个都对应一条以当前节点结尾、和为 target 的路径。DFS 进入节点时把 `sum` 记进表里，离开时**减回去**（回溯），保证表里只有当前这条链的信息。

这是把 #560（Subarray Sum Equals K）搬到树上。等做完 #560 再回来看这段会轻松很多，现在不写也完全没问题。

## exercise 答案要点

- ex1：见上面的 `countFrom`。空节点返回 0，`rest == 0` 记 1 条但继续往下。
- ex2：`if (!root) return 0; return subtreeSize(root) + totalOfAllSubtreeSizes(root->left) + totalOfAllSubtreeSizes(root->right);`
