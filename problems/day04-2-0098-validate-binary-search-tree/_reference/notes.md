# 98 参考解讲解

做完题再看。

## 整体思路

BST 的定义是「子树级」的约束，不是「父子级」的。把它翻译成可递归的形式：**每个节点都活在一个由祖先决定的开区间里**。根的区间是 `(-∞, +∞)`；进入左孩子时，右端点收紧为当前节点值；进入右孩子时，左端点收紧为当前节点值。任何节点跑出自己的区间，整棵树就不合法。

## 逐段说明

```cpp
return check(root, LLONG_MIN, LLONG_MAX);
```
用 `long long` 的两个极值当「无界」。为什么不是 `INT_MIN` / `INT_MAX`：节点值本身可以正好等于 `INT_MIN`，此时「值必须严格大于下界」就永远不成立，正确的树会被判错。换成更宽的类型，这个尴尬就消失了。

```cpp
if (node == nullptr) return true;
if (node->val <= lo || node->val >= hi) return false;
```
空子树没有任何节点，不可能违规，返回 `true`。开区间的判定用 `<=` 和 `>=` 出局，对应题目的「严格小于 / 严格大于」。

```cpp
return check(node->left, lo, node->val) && check(node->right, node->val, hi);
```
本题的心脏。左边只收窄上界、右边只收窄下界，另一端原样继承祖先传下来的值 —— 这正是「要压过所有祖先」的意思。`&&` 短路，左子树一旦失败就不会再查右子树。

## 复杂度

时间 O(n)，每个节点判一次；空间 O(h)。

## 另一个解法：中序遍历必须严格递增

BST 的中序遍历一定严格递增，反之亦然。所以：

```cpp
vector<int> v;
inorder(root, v);              // 第 94 题写过
return strictlyIncreasing(v);  // exercise 3 写过
```

正确，好理解，但要额外 O(n) 空间存整个序列。省空间的写法是遍历时只记住「上一个输出的值」：

```cpp
TreeNode* prev = nullptr;      // 用指针，才能表示"还没有上一个"
bool ok = true;
function<void(TreeNode*)> walk = [&](TreeNode* node) {
    if (node == nullptr || !ok) return;
    walk(node->left);
    if (prev != nullptr && prev->val >= node->val) ok = false;
    prev = node;
    walk(node->right);
};
```
这里 `prev` 用指针而不是 `int`，是为了区分「上一个值是 INT_MIN」和「还没有上一个」—— 和上面选 `long long` 是同一类考虑：**别让哨兵值和合法数据撞车**。

## exercise 答案要点

- ex1：先判两个孩子是否越界，再 `return childrenOk(left) && childrenOk(right);`。它对
  `{5, 4, 6, null, null, 3, 7}` 会返回 `true`，这就是它不能用的原因。
- ex2：`if (root->val <= lo || root->val >= hi) return false;` 然后两侧都原样传 `lo, hi`。
- ex3：`for (int i = 1; i < (int)v.size(); ++i) if (v[i] <= v[i-1]) return false;`，注意是 `<=`。
