# 543 参考解讲解

做完题再看。

## 整体思路

给每条路径找一个「拐点」——路径上深度最小的那个节点。路径要么在拐点处从左子树拐向右子树，要么只往一侧走（拐点是端点之一）。所以：

```
直径 = max over 每个节点 x { x 左边最长下行链的边数 + x 右边最长下行链的边数 }
```

而「x 左边最长下行链的边数」正是 `heightInEdges(x->left) + 1`。一次后序遍历就能在算高度的同时把每个节点的这个值都试一遍。

## 逐段说明

```cpp
int best = 0;
function<int(TreeNode*)> height = [&](TreeNode* node) -> int {
```
`best` 在递归外，`[&]` 捕获。`-> int` 是必须的：递归 lambda 不能自己推导返回类型，因为它在推导时还没定义完。

```cpp
if (node == nullptr) return -1;
```
以边计的高度，空树 -1。这样叶子节点得到 `1 + max(-1, -1) = 0`，符合「叶子到自己 0 条边」。

```cpp
int leftH = height(node->left);
int rightH = height(node->right);
best = max(best, leftH + rightH + 2);
```
`leftH + 1` 是从本节点走到左子树最深处的边数，右边同理，两段拼起来就是在本节点拐弯的最长路径。单节点树时是 `-1 + -1 + 2 = 0`，正确。

```cpp
return 1 + max(leftH, rightH);
```
返回给父节点的是高度，不是 `best`。这是全题最容易写错的一行：**返回值服务于父节点的计算，答案另存在 best 里**。这个「一次遍历，返回一个量、累积另一个量」的模式，在树上 DP 里会反复出现（#124 就是同一个模子）。

## 复杂度

时间 O(n)，空间 O(h)。对比一下朴素写法：外层遍历每个节点、内层各求一次高度，是 O(n·h)，n = 1e4 且树退化成链时约 1e8 次操作，可能超时。差别只在于把高度「顺路」返回还是「重新算一遍」。

## 易错点回顾

- 边数 vs 节点数：本题问边。用本文这套定义（空 = -1）时拐点值是 `leftH + rightH + 2`。
- 答案初值 0 而不是 -1：树至少有一个节点，最小直径就是 0。

## exercise 答案要点

- ex1：`if (!root) return -1; return 1 + max(heightInEdges(root->left), heightInEdges(root->right));`
- ex2：与解法同一个骨架，记录的量换成 `abs(leftH - rightH)`。这个量就是 CS225 里 AVL 的平衡因子，全树最大值 ≤ 1 就意味着这棵树是 AVL 平衡的。
