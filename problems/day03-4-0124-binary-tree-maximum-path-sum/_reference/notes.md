# 124 参考解讲解

做完题再看。

## 整体思路

一条路径一定有唯一的「最高点」—— 深度最小的那个节点。按最高点把所有路径分类，每个节点各管一类，答案就是各类最大值的最大值。于是一次后序遍历即可：在节点 node 处，用两个孩子已经算好的结果，既算出「以 node 为最高点的最优路径」去更新全局答案，又算出「从 node 向下的最优单链」返回给父亲。

这就是「树形 DP」的标准形态：**递归返回的量，和你真正想要的答案，不是同一个量**。

## 逐段说明

```cpp
int best = INT_MIN;
gain(root, best);
return best;
```
`best` 由引用一路传下去，所有递归层更新的是同一个变量。用 `INT_MIN` 起步是因为节点值可以全负；用 0 起步等于强行给答案设了个下界 0，`[-3]` 这种用例就会错。

```cpp
if (node == nullptr) return 0;
```
空孩子贡献 0。因为紧接着还要 `max(0, ...)` 夹一次，这个 0 读作「这边什么也不拿」，不会和真实路径和混淆。

```cpp
int leftGain = max(0, gain(node->left, best));
int rightGain = max(0, gain(node->right, best));
```
先递归、再夹 0，各调用一次并存进变量。夹 0 的含义是「某侧最优也是负的，那就不接那一侧」。注意不要写成在 `max` 里重复调用 `gain`，那会把子树重算一遍，复杂度从 O(n) 退化成指数。

```cpp
best = max(best, node->val + leftGain + rightGain);
return node->val + max(leftGain, rightGain);
```
本题的心脏。上一行是「以 node 为最高点」的路径，可以左右都要；下一行是要交给父亲的单链，只能要一边。前者不能作为返回值（它一旦再往上接就分叉了），后者不能直接当答案（它漏掉了在 node 处拐弯的路径）。

## 复杂度

每个节点恰好被访问一次，时间 O(n)；空间是递归栈 O(h)，链状树时退化到 O(n)。题目 n 最大 3·10^4，递归深度不会爆栈。

## 值得记住的模板

```cpp
int best = INT_MIN;                        // 或别的初值
int dfs(TreeNode* node) {
    if (node == nullptr) return <单位元>;
    int L = dfs(node->left), R = dfs(node->right);
    best = max(best, <在此处拐弯的答案>);   // 只记录，不返回
    return <能向上延伸的量>;                // 只返回，不记录
}
```
第 543 题（二叉树的直径）、第 687 题（最长同值路径）都是把这个模板里的两处方括号换掉而已。

## exercise 答案要点

- ex1：`return max(0, max(leftGain, rightGain));` 与 `return val + max(0, leftGain) + max(0, rightGain);`
- ex2：`if (root == nullptr) return 0;` 后两次递归存进变量，`return root->val + max(0, max(leftGain, rightGain));`
- ex3：`best` 声明在递归外，lambda 用 `[&]` 捕获；`visit` 返回子树和，`best = max(best, total);` 只记录不返回。
