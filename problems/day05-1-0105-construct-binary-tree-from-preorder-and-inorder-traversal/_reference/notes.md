# 105 参考解讲解

做完题再看。

## 整体思路

两串遍历的结构分别是：

```
preorder = [ 根 | 左子树的前序 | 右子树的前序 ]
inorder  = [ 左子树的中序 | 根 | 右子树的中序 ]
```

前序的第一个元素必然是根，而中序里根把两棵子树干净地隔开。所以：

1. `rootVal = preorder[0]`；
2. 在 `inorder` 里找到 `rootVal` 的位置 k，得知左子树有 k 个节点；
3. 用 k 把两串各切成两段，对左右两半递归；
4. 造出根节点，把两次递归的返回值挂上去。

值互不相同这个条件是必需的：有重复值时 k 不唯一，树也就不唯一。

## 逐段说明

```cpp
if (preorder.empty()) return nullptr;
```
base case。空的遍历序列对应空树，这一行同时兜住了「叶子的两个孩子」和「只有一侧孩子」两种情况，所以下面完全不需要判 `k == 0` 之类的特例。

```cpp
int k = 0;
while (inorder[k] != rootVal) ++k;
```
线性扫描找根。题目保证根一定在 `inorder` 里，所以不会越界。写成 `indexOf(inorder, rootVal)` 也一样。

```cpp
vector<int> preLeft(preorder.begin() + 1, preorder.begin() + 1 + k);
vector<int> inLeft(inorder.begin(), inorder.begin() + k);
vector<int> preRight(preorder.begin() + 1 + k, preorder.end());
vector<int> inRight(inorder.begin() + k + 1, inorder.end());
```
四刀。检查它们的长度是不是自洽，是最快的排错手段：`preLeft` 和 `inLeft` 都应该是 k 个，`preRight` 和 `inRight` 都应该是 `n - k - 1` 个。半开区间下长度就是「后减前」，`(1 + k) - 1 = k`，对上了。

这四行也是必须写成具名变量的原因：递归的形参是 `vector<int>&`，非 const 左值引用绑不了临时对象。

```cpp
TreeNode* root = new TreeNode(rootVal);
root->left = buildTree(preLeft, inLeft);
root->right = buildTree(preRight, inRight);
return root;
```
先造节点再挂子树。反过来先递归再造节点也行，顺序无所谓，但别忘了把两个返回值真的赋给 `left` / `right`——漏掉赋值是这题最常见的错，症状是返回的树只有一个根。

## 复杂度

每层递归里，找根 O(n)、复制四段 O(n)。树平衡时递归 O(log n) 层，总共 O(n log n)；树退化成一条链时 n 层，总共 O(n^2)。n ≤ 3000，最坏约 9 × 10^6 次 int 拷贝，毫秒级，够用。

## 进阶：O(n) 的写法

两处开销都能去掉。

**找根**：开工前把 `inorder` 的值到下标建成哈希表，之后每次查 O(1)。

```cpp
unordered_map<int, int> pos;
for (int i = 0; i < (int)inorder.size(); ++i) pos[inorder[i]] = i;
```

**复制**：改成只传下标区间，两串数组从头到尾只有一份。

```cpp
TreeNode* build(int preL, int preR, int inL, int inR) {
    if (preL > preR) return nullptr;
    int k = pos[preorder[preL]];
    int leftSize = k - inL;
    TreeNode* root = new TreeNode(preorder[preL]);
    root->left  = build(preL + 1, preL + leftSize, inL, k - 1);
    root->right = build(preL + leftSize + 1, preR, k + 1, inR);
    return root;
}
```

注意这里用的是**闭区间** `[preL, preR]`，空的判据是 `preL > preR`；而参考解用的是半开区间。同一道题里千万别混用。`leftSize = k - inL` 是关键：k 是全局下标，减去当前段的起点才是段内的左子树长度。

## exercise 答案要点

- ex1：`return vector<int>(v.begin() + from, v.begin() + to);`；`indexOf` 一个 for 循环即可，注意 `(int)v.size()`。
- ex2：`TreeNode* node = new TreeNode(val);` 然后两行赋值；`rightChain` 用 `tail` 指针边造边往右挂，空 vector 先返回 `nullptr`。
- ex3：见上面的四行切分，返回 `{preLeft, inLeft, preRight, inRight}`。
