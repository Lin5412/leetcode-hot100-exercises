# 101 参考解讲解

做完题再看。

## 整体思路

「整棵树对称」这个说法没法直接递归，因为它谈的是一棵树；改述成「根的左子树与右子树互为镜像」之后就能递归了，因为镜像关系谈的是**一对**子树，而它可以由更小的一对子树的镜像关系推出来。

这是树题里的一个通用手法：**当一个性质讲的是两棵子树之间的关系时，就让递归函数带两个节点参数。**

## 逐段说明

```cpp
if (root == nullptr) return true;
return isMirror(root->left, root->right);
```
空树对称。非空时把问题交给两参数的辅助函数，从此再也不用管根。

```cpp
if (a == nullptr && b == nullptr) return true;
if (a == nullptr || b == nullptr) return false;
if (a->val != b->val) return false;
```
三个基准情形，顺序是被强制的：第三行要读 `a->val`，所以前两行必须已经排除掉任何一个为空的可能。`&&` 和 `||` 的位置也不能互换 —— 第一行问「是不是两个都空」，第二行问「是不是还剩一个空的」。

```cpp
return isMirror(a->left, b->right) && isMirror(a->right, b->left);
```
唯一有创造性的一行。镜面对着中轴：a 的左边照到的是 b 的右边。把它写成 `(a->left, b->left)` 就变成了判断两棵树是否相同（exercise 1），那个版本对 `{1,2,2,null,3,null,3}` 会误判成 `true`。

## 复杂度

每对节点最多访问一次，时间 O(n)；空间是递归深度 O(h)，最坏 O(n)。

## Follow-up：迭代写法

exercise 2 已经用 `stack<pair<TreeNode*, TreeNode*>>` 迭代地判过「两棵树相同」。改成本题只要改压栈的配对方式：

```cpp
st.push({x->left, y->right});
st.push({x->right, y->left});
```

把 `stack` 换成 `queue`（`q.front()` 取队首，其余同名）也一样对：这里只关心「所有配对是否都成立」，检查顺序无所谓。这是它和第 94 题中序迭代的区别 —— 那里顺序就是答案本身，容器不能随便换。

## exercise 答案要点

- ex1：三个基准情形 + `return sameTree(a->left, b->left) && sameTree(a->right, b->right);`
- ex2：`pair<TreeNode*, TreeNode*> top = st.top(); st.pop();` 取出后先判两个空的情况，`continue` 跳过成对为空的配对，最后压入两对孩子。
