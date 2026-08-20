# 78 参考解讲解

做完题再看。

## 整体思路

一个子集 = 对每个元素做一次「要 / 不要」的决策。n 个元素就是 n 次二选一，搜索树深度 n、每层两个分支、共 2^n 个叶子，每个叶子恰好对应一个子集。不需要 `used`，也不需要 `start`，因为决策是按下标顺序逐个做的，同一个子集不可能被生成两次。

## 逐段说明

```cpp
function<void(int)> dfs = [&](int i) {
    if (i == n) { res.push_back(path); return; }
    dfs(i + 1);                 // 不要 nums[i]
    path.push_back(nums[i]);    // 要 nums[i]
    dfs(i + 1);
    path.pop_back();
};
```
「不要」这一支什么都不用做，直接递归；「要」这一支才需要 push / pop 配对。base case 无条件收 `path`，所以 `i == n` 且 `path` 为空的那条路径自然产出了空集。

先写「不要」再写「要」，产出的顺序是 `[], [3], [2], [2,3], [1], ...`；反过来写顺序不同但集合相同。LeetCode 接受任意顺序。

## 另一种写法：位运算

```cpp
int n = nums.size();
vector<vector<int>> res;
for (int mask = 0; mask < (1 << n); ++mask) {
    vector<int> cur;
    for (int i = 0; i < n; ++i)
        if (mask >> i & 1) cur.push_back(nums[i]);
    res.push_back(cur);
}
return res;
```

没有递归、没有回溯，两层循环写完。子集问题里这个写法通常更省事，值得作为默认选择记住；但它只适用于「所有 2^n 个组合都要」的场景，一旦需要剪枝（比如第 39 题）就必须回到递归。

## 复杂度

两种写法都是时间 O(n · 2^n)、额外空间 O(n)。注意 2^n 个答案本身就有 O(n · 2^n) 的总规模，所以这个复杂度是下界，不可能更快。

## exercise 答案要点

- ex1：`dfs(i + 1, sum)` 与 `dfs(i + 1, sum + nums[i])` 两支；把和作为参数传下去就不需要撤销动作。
- ex2：`if (mask >> i & 1) res.push_back(nums[i]);`，以及 `return 1 << n;`
