# 102 参考解讲解

做完题再看。

## 整体思路

BFS 天然就是按层推进的，唯一要补的是「一层在哪里结束」。答案是那个几乎不用证明的观察：

> 每次 `while` 循环体开始的瞬间，队列里装的恰好是同一层的全部节点，一个不多一个不少。

所以只要在进内层循环前把 `q.size()` 抄下来，接着精确地取出那么多个，这一轮处理的就正好是一整层。这个「快照当前 size」的写法在所有按层 BFS 的题里都一样。

## 逐段说明

```cpp
vector<vector<int>> res;
if (root == nullptr) return res;
```
空树的守卫。少了它，下面 `q.push(root)` 会把空指针压进队列，第一次 `cur->val` 就崩。

```cpp
int levelSize = (int)q.size();
vector<int> level;
```
`levelSize` 必须在循环外先取。循环体里会往队列尾部追加下一层的节点，`q.size()` 是一直在变的，直接写进 `for` 的条件就切不出层。`(int)` 是为了避免 `size_t` 与 `int i` 比较的 `-Wall` 告警。

```cpp
TreeNode* cur = q.front();
q.pop();
```
C++ 的 `queue::pop()` 返回 `void`，不像有些语言的 `dequeue` 会把元素还给你。取值和出队永远是这两行连写。

```cpp
if (cur->left != nullptr) q.push(cur->left);
if (cur->right != nullptr) q.push(cur->right);
```
把空判断放在**压入**的地方，队列里就永远只有真节点，取出后可以放心 `cur->val`。另一种写法是允许空指针进队、取出后再判，能少写点字，但会让队列里混着空指针，`q.size()` 也就不再等于这一层的真实节点数——恰好破坏上面那个观察。所以这里选前者。

## 复杂度

每个节点入队一次出队一次，时间 O(n)。队列峰值是最宽的那一层，完全二叉树时约 n/2，额外空间 O(n)。

## 另一条路：DFS

按层这件事并不非要队列。递归时把 `depth` 一路传下去，第一次到达某个 depth 就给 `res` 追加一个空层：

```cpp
if (depth == (int)res.size()) res.push_back({});
res[depth].push_back(node->val);
```

这正是第 199 题 ex1 练的写法。两种都对，BFS 更贴合「层」的直觉，DFS 代码更短。

## exercise 答案要点

- ex1：`queue<TreeNode*> q; q.push(root);` 然后 `while (!q.empty())` 里 `front` + `pop` + 压非空孩子。
- ex2：与 ex1 完全相同，只是外层多了一圈 `while`，每轮先 `levelSize = (int)q.size()` 再 `for` 恰好 `levelSize` 次。把 `res.push_back(levelSize)` 换成收集值就是原题。
