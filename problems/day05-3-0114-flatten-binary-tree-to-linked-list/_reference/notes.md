# 114 参考解讲解

做完题再看。

## 整体思路

题目要的顺序就是前序遍历，所以只要先把节点按前序收进一个 `vector<TreeNode*>`，再从头到尾重新接一遍指针即可。两步彻底分开，避免了「改指针的同时还要靠指针继续遍历」这个自相矛盾的局面。

关键点是收集的是**节点指针**而不是值。`nodes[i]` 和树里的那个节点是同一个对象，写 `nodes[i]->left = nullptr` 改的就是真树。

## 逐段说明

```cpp
vector<TreeNode*> nodes;
function<void(TreeNode*)> dfs = [&](TreeNode* node) {
    if (node == nullptr) return;
    nodes.push_back(node);
    dfs(node->left);
    dfs(node->right);
};
dfs(root);
```
标准前序：自己、左、右。空树时 `nodes` 是空的，后面的循环一次都不进，函数安全地什么都不做。

```cpp
for (int i = 0; i < (int)nodes.size(); ++i) {
    nodes[i]->left = nullptr;
    if (i + 1 < (int)nodes.size()) {
        nodes[i]->right = nodes[i + 1];
    } else {
        nodes[i]->right = nullptr;
    }
}
```
两件事都要做：清空 `left`，以及把 `right` 指向下一个。最后一个节点没有下一个，`right` 必须显式置空，否则它还挂着自己原来的子树，链表就变成了一个环形的怪东西。

## 为什么不能边走边改

一个很自然但错误的想法是「把左子树整个挪到右边去」：

```cpp
root->right = root->left;   // 原来的右子树彻底丢了
```

赋值的一瞬间，指向原右子树的唯一指针被覆盖，那半棵树再也找不回来。要边走边改，就必须**先把右子树存到一个临时变量里**，这正是下面 O(1) 解法在做的事。

## 进阶：O(1) 额外空间

题目的 Follow up。核心观察：一个节点摊平后，它右边紧跟着的是它的整个左子树，而原来的右子树要接到「左子树的前序最后一个节点」后面——那个节点就是沿着左子树一路向右走到底的那个。

```cpp
TreeNode* cur = root;
while (cur != nullptr) {
    if (cur->left != nullptr) {
        TreeNode* pre = cur->left;
        while (pre->right != nullptr) pre = pre->right;
        pre->right = cur->right;   // 原右子树挂到左子树的最右端
        cur->right = cur->left;    // 左子树上位
        cur->left = nullptr;
    }
    cur = cur->right;
}
```

没有递归也没有 vector，额外空间就是两个指针。时间仍是 O(n)：每条边最多被 `pre` 的内层循环走一次。

还有一种介于两者之间的写法，是把前序倒过来做（右、左、自己），用一个 `prev` 记住上一个处理过的节点：

```cpp
TreeNode* prev = nullptr;
function<void(TreeNode*)> dfs = [&](TreeNode* node) {
    if (node == nullptr) return;
    dfs(node->right);
    dfs(node->left);
    node->right = prev;
    node->left = nullptr;
    prev = node;
};
```

代码最短，但递归栈是 O(h)，严格说不算 O(1)。三种都对，面试里能说出第二种就够了。

## 复杂度

参考解时间 O(n)，额外空间 O(n)（存了 n 个指针）。进阶解时间 O(n)，额外空间 O(1)。

## exercise 答案要点

- ex1：和普通前序遍历唯一的差别是 `res` 的元素类型是 `TreeNode*`，`res.push_back(node)` 而不是 `node->val`。
- ex2：一个 for 循环里做两件事，最后一个节点的 `right` 单独置空；空 vector 直接什么都不做，不要碰 `nodes.back()`。
