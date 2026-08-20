# 39 参考解讲解

做完题再看。

## 整体思路

组合不看顺序，所以必须给搜索强加一个方向：规定选出来的下标序列非递减。做法是把 `start` 传进递归，每层的循环从 `start` 开始。因为本题允许重复取同一个数，递归时传的是 `i` 而不是 `i + 1`。

递归携带「还差多少」（`remain`）而不是「已经凑了多少」（`sum`），这样终止条件就是干净的 `remain == 0`，剪枝条件也直接：当前候选数比 `remain` 还大，这条路必死。

## 逐段说明

```cpp
sort(candidates.begin(), candidates.end());
```
排序本身不是为了正确性（本题候选互不相同，不排序也对），而是为了让下面的 `break` 成立。LeetCode 的签名是 `vector<int>&`，非 const 引用，所以可以原地排。

```cpp
if (remain == 0) { res.push_back(path); return; }
```
注意没有 `remain < 0` 的分支 —— 因为下面的 `break` 已经保证不会选出让 `remain` 变负的数。如果你没写剪枝，就必须补一个 `if (remain < 0) return;`。

```cpp
for (int i = start; i < (int)candidates.size(); ++i) {
    if (candidates[i] > remain) break;
```
排序之后，`candidates[i]` 太大意味着它之后的全都太大，所以是 `break` 不是 `continue`。这一条就是本题唯一的剪枝，去掉它在 `target` 较大时会明显变慢。

```cpp
    path.push_back(candidates[i]);
    dfs(i, remain - candidates[i]);
    path.pop_back();
}
```
`dfs(i, ...)`：下一层还可以再选第 i 个数，这就是「无限次重复取」。改成 `dfs(i + 1, ...)` 就变成第 40 题（每个数只用一次）。

## 复杂度

搜索树的叶子数难以精确刻画，常见上界写成 O(n^(target / min(candidates)))。剪枝后实际非常快。额外空间 O(target / min) 的递归深度。

## exercise 答案要点

- ex1：`res.push_back(path)` 存副本；task 2 里 `snapshot` 在 `path` 被清空后依然完整，这就是副本语义的证明。
- ex2：循环 `for (int i = start; ...)`，递归传 `dfs(i)`，终止条件 `path.size() == k`。
- ex3：`sort` 之后 `for (int x : c) { if (x > limit) break; ++cnt; }`；`breakPoint` 从 `start` 扫到第一个超标下标，扫完返回 `c.size()`。
