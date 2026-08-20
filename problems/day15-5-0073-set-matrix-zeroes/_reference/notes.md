# 73 参考解讲解

做完题再看。

## 整体思路

两个独立的决定：

**决定一：必须两趟。** 先把「哪些行要清零、哪些列要清零」全部确定下来，再统一执行。一趟边扫边清会让新写的 0 被后续的扫描当成原始的 0，雪球滚到整个矩阵全 0。

**决定二：标记存在哪。** 需要 m 个行标记加 n 个列标记。矩阵的第一列刚好有 m 格、第一行刚好有 n 格，直接征用它们，额外空间就降到 O(1)。代价是这 m + n 格自己的原始信息被覆盖，所以先用两个 `bool` 抢救出来。

## 逐段说明

```cpp
bool firstRowZero = false;
bool firstColZero = false;
for (int c = 0; c < cols; ++c) if (matrix[0][c] == 0) firstRowZero = true;
for (int r = 0; r < rows; ++r) if (matrix[r][0] == 0) firstColZero = true;
```
必须是两个 `bool` 而不是一个。第一行和第一列在 `matrix[0][0]` 处重叠：如果 `matrix[0][0] == 0`，那么第一行和第一列都要清零；但如果 0 出现在 `matrix[0][3]`，只有第一行要清零，第一列不该动。一个标志位区分不了这两种情况。

```cpp
for (int r = 1; r < rows; ++r)
    for (int c = 1; c < cols; ++c)
        if (matrix[r][c] == 0) { matrix[r][0] = 0; matrix[0][c] = 0; }
```
两层都从 1 开始。这一步只处理「内部」的 0，因为第一行第一列现在的身份是记事本，不是数据。此后 `matrix[r][0] == 0` 的含义变成「第 r 行需要清零」，`matrix[0][c] == 0` 的含义变成「第 c 列需要清零」。

```cpp
for (int r = 1; r < rows; ++r)
    for (int c = 1; c < cols; ++c)
        if (matrix[r][0] == 0 || matrix[0][c] == 0) matrix[r][c] = 0;
```
读标记、写数据，同样只碰内部。`||` 而不是 `&&`：行要清零或者列要清零，这一格就得是 0。

```cpp
if (firstRowZero) for (int c = 0; c < cols; ++c) matrix[0][c] = 0;
if (firstColZero) for (int r = 0; r < rows; ++r) matrix[r][0] = 0;
```
放在最后。第一行第一列此刻还兼着记事本的身份，提前刷掉就等于把标记擦了。等上一段读完了标记，它们才可以恢复成普通数据被覆盖。

顺带一提，这两句的先后无所谓：如果两个 `bool` 都为真，`matrix[0][0]` 被写两次 0，结果一样。

## 复杂度

时间 O(m·n)：一共四趟扫描，每趟 O(m·n) 或 O(m+n)。额外空间 O(1)：两个 `bool` 加几个 `int`。

## 退一步的写法

面试里如果一时想不到征用第一行第一列，先写 O(m+n) 的版本也完全能接受，而且更不容易出错：

```cpp
vector<bool> zeroRow(rows, false), zeroCol(cols, false);
// 第一趟：填 zeroRow / zeroCol
// 第二趟：if (zeroRow[r] || zeroCol[c]) matrix[r][c] = 0;
```

写出来之后再说一句「可以把这两个数组挪进矩阵的第一行第一列，把空间降到 O(1)，代价是要额外记两个标志位」，效果比憋着不写强得多。

## exercise 答案要点

- ex1：扫行时 `r` 固定、`c` 从 0 到 `cols - 1`；扫列时 `c` 固定、`r` 从 0 到 `rows - 1`。看到 0 立刻 `return true`，循环走完 `return false`。
- ex2：同样两个循环形状，把 `if (... == 0) return true` 换成 `matrix[r][c] = 0`。
- ex3：两层循环都从 1 开始，`if (matrix[r][c] == 0) { matrix[r][0] = 0; matrix[0][c] = 0; }`。注意 `(r, c)` 那一格本身不动——它已经是 0 了。
