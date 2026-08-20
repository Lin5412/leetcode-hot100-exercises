# 230 参考解讲解

做完题再看。

## 整体思路

BST 的中序遍历是升序序列，所以「第 k 小」= 中序遍历中第 k 个被访问的节点。剩下的只是别把整棵树都走完：数到 k 就停。

## 逐段说明

```cpp
int seen = 0;
int ansValue = 0;
```
两个状态放在递归外面。`seen` 是已经"报数"的节点个数，`ansValue` 是答案。lambda 用 `[&]` 捕获它们，所有递归层共享同一份。

```cpp
if (node == nullptr || seen >= k) return;
```
一句话干两件事：空节点返回（base case），已经找到答案就直接返回（提前停止）。后半句是关键——C++ 的 `return` 只能结束当前这层调用，没有「跳出整个递归」的语句，所以必须在每层入口自己拦一次。

```cpp
dfs(node->left);
if (seen >= k) return;
++seen;
if (seen == k) { ansValue = node->val; return; }
dfs(node->right);
```
左子树走完后要再查一次 `seen >= k`：答案可能就在左子树里，这时本节点不该继续报数。`++seen` 与判断 `seen == k` 之间的顺序决定了 k 是 1-indexed 还是 0-indexed，先加再判就是 1-indexed。

## 复杂度

时间 O(h + k)：沿最左链下降 h 层，之后每弹出一个节点就消耗一个 k。空间 O(h) 递归栈。最坏情况（链状 BST）h = n。

如果写成「先收集整棵中序序列再取 `res[k-1]`」，时间和空间都是 O(n)。本题 n ≤ 1e4，一样能过，代码更短，作为第一版完全可以。

## 关于官方 Follow up

题目问：如果树频繁插入删除、还要频繁查第 k 小，怎么优化？标准答案是**给每个节点增加一个「左子树节点数」字段**，查询时像二分一样往下走：设当前节点左子树有 L 个节点，则
- k == L + 1 → 当前节点就是答案；
- k <= L → 进左子树；
- 否则 k -= L + 1，进右子树。

这样单次查询是 O(h)，插入删除时顺路维护这个计数。这就是 order-statistic tree，你在 CS225 见过的 AVL 加一个 size 字段即可。面试问到能说出这段就够了，不必真写。

## exercise 答案要点

- ex1：`function<void(TreeNode*)> visit = [&](TreeNode* node) { if (!node) return; visit(node->left); res.push_back(node->val); visit(node->right); };`
- ex2：见上面的骨架，只是记录点在 `++seen` 之后、两次递归之前（前序位置）。
