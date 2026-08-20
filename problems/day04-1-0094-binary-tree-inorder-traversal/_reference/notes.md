# 94 参考解讲解

做完题再看。

## 整体思路

中序遍历的定义直接就是代码：左子树、本节点、右子树。唯一的工程问题是「结果放哪」—— 递归的每一层都要往同一个 `vector` 里追加，所以把 `vector` 声明在公开函数里，用引用传给递归的辅助函数。

## 逐段说明

```cpp
vector<int> res;
walk(root, res);
return res;
```
公开函数只负责准备容器、启动递归、交回结果。这个「外壳 + 私有递归」的分工在树题里几乎是固定搭配，因为 LeetCode 给的签名往往不带你需要的额外参数。

```cpp
void walk(TreeNode* node, vector<int>& out) {
    if (node == nullptr) return;
    walk(node->left, out);
    out.push_back(node->val);
    walk(node->right, out);
}
```
`vector<int>& out` 的 `&` 是关键：没有它，每层递归拿到的是一份拷贝，往里 `push_back` 谁也看不见，最终结果是空的，而且编译器不会给任何提示。

三行主体的顺序就是「中序」的定义。把 `push_back` 提到最前是前序，挪到最后是后序 —— 遍历函数的全部差别仅此一行。

`walk` 必须声明在调用它的 `inorderTraversal` 之前吗？在**类的内部**不需要：类里的成员函数互相可见，与书写顺序无关。这也是把它写成 `private:` 成员而不是全局函数的一个便利。

## 复杂度

时间 O(n)。空间：递归栈深度等于树高 h，平衡时 O(log n)，链状树退化到 O(n)。存答案的 `vector` 是 O(n)，但那是返回值，通常不计。

## Follow-up：不用递归

exercise 3 练的是前序的迭代写法（弹出即输出，先压右孩子再压左孩子）。中序的迭代写法要绕一点，因为节点要「等左子树走完再输出」：

```cpp
vector<int> res;
stack<TreeNode*> st;
TreeNode* cur = root;
while (cur != nullptr || !st.empty()) {
    while (cur != nullptr) {      // 一路向左，边走边压栈
        st.push(cur);
        cur = cur->left;
    }
    cur = st.top();               // 左边到底了，弹出并输出
    st.pop();
    res.push_back(cur->val);
    cur = cur->right;             // 转向右子树，重复
}
return res;
```

内层循环把「一路向左」显式化，外层的 `cur != nullptr || !st.empty()` 保证两种情形都不漏。面试里被要求「不用递归」时就是这段。递归解已经能 AC，这段属于加分项，理解了再抄。

## exercise 答案要点

- ex1：`nodeCount` 是 `if (root == nullptr) return 0; return 1 + nodeCount(left) + nodeCount(right);`；`leafCount` 多一个基准情形 `if (left == nullptr && right == nullptr) return 1;`，注意它必须写在空指针判断之后。
- ex2：把 `res.push_back(node->val)` 放在两次递归之前。
- ex3：`st.top()` 取值、`st.pop()` 删除是两句；压栈顺序是先右后左。
