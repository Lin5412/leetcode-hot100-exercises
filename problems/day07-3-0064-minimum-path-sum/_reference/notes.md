# 64 参考解讲解

做完题再看。

## 整体思路

- 状态：`dp[i][j]` = 从 (0,0) 走到 (i,j) 的最小路径和。
- 转移：`dp[i][j] = grid[i][j] + min(dp[i-1][j], dp[i][j-1])`。
- 边界：`dp[0][0] = grid[0][0]`；第 0 行、第 0 列是各自方向上的前缀和。
- 顺序：i 递增、j 递增，与 #62 完全相同。

## 逐段说明

```cpp
int m = (int)grid.size();
int n = (int)grid[0].size();
vector<vector<int>> dp(m, vector<int>(n, 0));
dp[0][0] = grid[0][0];
for (int j = 1; j < n; ++j) dp[0][j] = dp[0][j - 1] + grid[0][j];
for (int i = 1; i < m; ++i) dp[i][0] = dp[i - 1][0] + grid[i][0];
```
两条边界写成「前一格的 dp 加本格的 grid」，就是前缀和的递推形式，不用先算再存两遍。`grid[0].size()` 取列数，题目保证每行等长。

```cpp
for (int i = 1; i < m; ++i) {
    for (int j = 1; j < n; ++j) {
        dp[i][j] = grid[i][j] + min(dp[i - 1][j], dp[i][j - 1]);
    }
}
return dp[m - 1][n - 1];
```
从 (1,1) 开始，两个前驱都在表内，不需要任何越界判断——**边界先填好，主循环就能写得干干净净**，这是二维 DP 的标准结构，值得当成模板背下来。

`min(a, b)` 来自 `<algorithm>`，`check.h` 里的 `bits/stdc++.h` 已经带上了；LeetCode 的默认头文件也带。

## 为什么这个贪心式的转移是对的

到 (i,j) 的任意一条路，去掉最后一步，就是到 (i-1,j) 或 (i,j-1) 的一条路。而「到 (i,j) 的最优路」去掉最后一步之后，必须是到那个前驱的最优路——否则把它换成更优的，整条路会更便宜，矛盾。这就是最优子结构，DP 成立的前提。

顺带一提：本题**不能**用贪心（每步选眼前小的那格），反例随手能造。DP 和贪心的区别就在于 DP 把所有前驱都留着比较。

## 空间优化

`dp[i][j]` 只依赖上一行和本行左边，所以一维数组够用：

```cpp
vector<int> row(n, 0);
row[0] = grid[0][0];
for (int j = 1; j < n; ++j) row[j] = row[j - 1] + grid[0][j];
for (int i = 1; i < m; ++i) {
    row[0] += grid[i][0];
    for (int j = 1; j < n; ++j) {
        row[j] = grid[i][j] + min(row[j], row[j - 1]);
    }
}
return row[n - 1];
```
和 #62 一样，`row[j]` 读到的是上一行，`row[j-1]` 读到的是本行。再狠一点可以直接把结果写回 `grid`（题目给的是非 const 引用），额外空间 O(1)——但改调用方的输入在工程里是坏习惯，面试可以提一句「如果允许改输入」。

## 复杂度

时间 O(m·n) ≤ 4e4，空间 O(m·n)（一维版 O(n)）。最大可能的和是 200 × 400 = 80000，`int` 绰绰有余。

## 路径倒推（exercise 3）

```cpp
while (true) {
    path.push_back(grid[r][c]);
    if (r == 0 && c == 0) break;
    if (r == 0) --c;
    else if (c == 0) --r;
    else if (dp[r - 1][c] < dp[r][c - 1]) --r;
    else --c;
}
reverse(path.begin(), path.end());
```

这是 DP 的通用套路：**表里存最优值，倒着走一遍就能还原出取到最优值的那条决策序列**。另一种做法是填表时额外记一张 `from[i][j]`，空间换掉这段比较。有并列最优时两种做法都只能给出其中一条。

exercise 3 里给你的 `costTable` 是不带记忆化的朴素递归，指数级，只能跑 3×3 的小格子；它和参考解的关系正是 #70 exercise 1 与 exercise 3 的关系。

## exercise 答案要点

- ex1：`out[k] = v[k]; if (k > 0) out[k] += out[k-1];`，空输入返回空。
- ex2：三个 `-1` 分支写在 `min` 之前。
- ex3：`r == 0` / `c == 0` 两个退化分支必须在比较之前，最后别忘了 `reverse`。
