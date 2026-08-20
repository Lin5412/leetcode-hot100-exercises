# 199 参考解讲解

做完题再看。

## 整体思路

要的是每层最右边的节点。与其「先按层收齐再取最后一个」，不如换个访问顺序让最右边的节点**最先**被访问到：前序遍历里先递归右子树、再递归左子树，那么每一层第一个被访问的节点就是这一层最右边的那个。

于是问题变成「怎么知道这是我第一次到达这个深度」，判据只有一句：

```cpp
if (depth == (int)res.size()) res.push_back(node->val);
```

完整解法：

```cpp
vector<int> res;
function<void(TreeNode*, int)> dfs = [&](TreeNode* node, int depth) {
    if (node == nullptr) return;
    if (depth == (int)res.size()) res.push_back(node->val);
    dfs(node->right, depth + 1);
    dfs(node->left, depth + 1);
};
dfs(root, 0);
```

## 那个判据为什么成立

`res` 的下标就是深度，且只增不改。要到达深度 d，必须先经过深度 d-1 的某个节点，而那个节点在往下递归之前已经执行过这句判断了。所以任何时刻 `res.size()` 恰好等于「已经记录过的层数」，也就是「第一个还没记录过的深度」。`depth == res.size()` 为真，当且仅当这是第一次踏进这一层。

推论：判据只能写 `==`。写 `>=` 在这个不变量下等价，但一旦你哪天改成了别的遍历顺序就会静默出错；写成 `>` 则一个都记不上。

## 逐段说明

```cpp
if (node == nullptr) return;
```
唯一的边界处理。空树时 `dfs(root, 0)` 立刻返回，`res` 保持为空，正好是要求的 `[]`。

```cpp
dfs(node->right, depth + 1);
dfs(node->left, depth + 1);
```
整道题的全部技巧就在这两行的顺序上。交换它们就得到左视图。如果提交后每个答案都错、而且错成了那一层最左边的值，不用查别的，就是这里反了。

## 常见的错误理解

「一路沿 `right` 指针走到底」不是右视图。例 2 的树 `[1,2,3,4,null,null,null,5]` 里，根的右孩子 3 没有任何孩子，而第 2、3 层能看到的是 4 和 5，它们全在左子树里，而且 5 还是 4 的左孩子。右视图是**按层**取最右，不是按指针链走。

## 另一条路：BFS

第 102 题的层序遍历改一个字就行：

```cpp
for (int i = 0; i < levelSize; ++i) {
    TreeNode* cur = q.front();
    q.pop();
    if (i == levelSize - 1) res.push_back(cur->val);   // 这一层的最后一个
    ...
}
```

复杂度完全一样，写法更直白。两种都对，实现哪种取决于你当时脑子里先浮现的是「层」还是「第一次到达」。

## 复杂度

每个节点访问一次，时间 O(n)。DFS 版空间是递归栈 O(h)，链形树最坏 O(n)；BFS 版空间是最宽一层 O(n)。本题 n ≤ 100，随便写。

## exercise 答案要点

- ex1：`function<void(TreeNode*, int)> dfs`，`if (depth == (int)res.size()) res.push_back(0);` 然后 `res[depth] += 1;`，最后 `dfs(root, 0)`。注意它的输出和 102 的 `ex2_level_sizes` 一模一样，只是一个用队列一个用递归。
- ex2：普通前序，把 `dfs(node->right)` 写在 `dfs(node->left)` 前面。
