# 74 参考解讲解

做完题再看。

## 整体思路

题目给的两条性质合起来等价于一句话：把矩阵按行拼接成一维，得到的是一个有序数组。于是直接在下标区间 `[0, m*n-1]` 上做标准二分，取值时把下标 `k` 还原成 `(k / cols, k % cols)`。

这个「在虚拟数组上二分」的套路值得记住：只要能用 O(1) 的公式从下标算出元素，二分就不要求数据真的存在一个连续容器里。

## 逐段说明

```cpp
int rows = (int)matrix.size();
int cols = (int)matrix[0].size();
```
`size()` 是 `size_t`，与 `int` 混算会触发 `-Wall` 的符号比较警告，所以在源头转一次，后面全用 `int`。题目保证 `m, n >= 1`，所以 `matrix[0]` 一定存在，不必判空。

```cpp
int lo = 0, hi = rows * cols - 1;
while (lo <= hi) {
    int mid = lo + (hi - lo) / 2;
```
闭区间模板：搜索范围是 `[lo, hi]` 两端都算数，所以循环条件是 `<=`，退出时 `lo > hi` 表示区间空了。`lo + (hi - lo) / 2` 与 `(lo + hi) / 2` 在本题数值下等价，但前者在 `lo`、`hi` 都接近 `2^31` 时不会溢出，是免费的好习惯。

```cpp
int value = matrix[mid / cols][mid % cols];
if (value == target) return true;
if (value < target) lo = mid + 1;
else hi = mid - 1;
```
注意除的是**列数**，不是行数：一维下标里每 `cols` 个元素换一行。三个分支都把区间真正缩小了（`mid` 被排除掉），这是二分不死循环的充要条件。

## 复杂度

时间 O(log(m·n))，即 O(log m + log n)；额外空间 O(1)。

## 另一种写法

先用二分找到「最后一个行首 <= target 的行」，再在该行内二分。复杂度同级，但要多写一次二分，还多一处边界判断（target 比第一个行首还小时行号会是 -1）。本题不推荐，但在**行之间没有首尾衔接性质**的题里（例如第 240 题 Search a 2D Matrix II），一维展开的做法就失效了，必须换思路。

## exercise 答案要点

- ex1：`int cols = (int)m[0].size(); return r * cols + c;` 与 `return m[k / cols][k % cols];`
- ex2：`midOf` 就是 `lo + (hi - lo) / 2`；`findIndex` 是上面的闭区间模板，找不到返回 -1。
