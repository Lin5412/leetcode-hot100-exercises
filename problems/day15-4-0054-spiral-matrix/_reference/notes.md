# 54 参考解讲解

做完题再看。

## 整体思路

用四个**闭区间**边界 `top / bottom / left / right` 表示「还没读的那块矩形」。一轮循环读掉这块矩形的最外圈，然后四个边界各往里收一格。收到 `top > bottom` 或 `left > right` 就说明什么都不剩了。

读一圈是四趟直线：上边一行向右、右边一列向下、下边一行向左、左边一列向上。整段代码里除了 `push_back` 只有加减 1，没有方向变量、没有 visited 标记、没有转弯判断。

## 逐段说明

```cpp
int top = 0;
int bottom = (int)matrix.size() - 1;
int left = 0;
int right = (int)matrix[0].size() - 1;
```
`matrix[0]` 是第 0 行，本身是一个 `vector<int>`，所以列数是 `matrix[0].size()`。题目保证 m、n 至少为 1，所以 `matrix[0]` 一定存在，不必先判空。两个 `(int)` 不是装饰：`size()` 的类型是 `size_t`（无符号），无符号的 0 减 1 会绕成 `18446744073709551615`，`right` 一旦变成这个值，`c <= right` 永远为真。

```cpp
while (top <= bottom && left <= right) {
```
闭区间，所以两边都用 `<=`。任一维空了就结束。

```cpp
for (int c = left; c <= right; ++c) out.push_back(matrix[top][c]);
for (int r = top + 1; r <= bottom; ++r) out.push_back(matrix[r][right]);
```
第 1 趟走整条上边；第 2 趟从 `top + 1` 起，跳过刚读过的右上角。这两趟不需要任何守卫：当 `top == bottom` 时第 2 趟的起点 `top + 1` 已经大于终点 `bottom`，循环自然跑零次。

```cpp
if (top < bottom && left < right) {
    for (int c = right - 1; c >= left; --c) out.push_back(matrix[bottom][c]);
    for (int r = bottom - 1; r > top; --r) out.push_back(matrix[r][left]);
}
```
这个 `if` 是全题唯一的坑。`top == bottom`（只剩一行）时，第 3 趟会把刚读过的那一行倒着再读一遍；`left == right`（只剩一列）时，第 4 趟会把右边那一列再读一遍。所以这两趟只在矩形真的有四条边时才执行。

第 4 趟写成 `r > top` 而不是 `r >= top`，是为了跳过左上角——它在第 1 趟已经读过了。

```cpp
++top; --bottom; ++left; --right;
```
四个边界同时往里收一格，剩下的仍然是一个矩形，进入下一轮。

## 复杂度

时间 O(m·n)：每个格子恰好被 `push_back` 一次。额外空间 O(1)，不计返回值。

## 关于另一种写法

也有人用「方向数组 + 撞墙右转 + visited 标记」来做：`dr[4] = {0,1,0,-1}`、`dc[4] = {1,0,-1,0}`，走不动就 `dir = (dir + 1) % 4`。它更通用（在别的网格题里会用到方向数组），但这题需要一个 O(m·n) 的 visited 矩阵，或者靠改写原矩阵来标记，都不如边界收缩干净。方向数组这个套路后面的 BFS / 岛屿类题目会正式练。

## exercise 答案要点

- ex1：`int step = (from <= to) ? 1 : -1;` 然后 `for (int i = from; i != to + step; i += step)`。停止条件写成 `i != to + step` 是为了让正反两个方向共用一份代码；写成 `i <= to` 只在正向成立。
- ex2：四趟 + 一个 `if (top < bottom && left < right)` 包住后两趟，第 2 趟起点 `top + 1`、第 3 趟起点 `right - 1`、第 4 趟终点 `top + 1`（写作 `r > top`）。
