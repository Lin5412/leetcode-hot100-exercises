# 35 参考解讲解

做完题再看。

## 整体思路

标准闭区间二分，唯一的改动在结尾：找不到时不返回 `-1`，而是返回 `lo`。

```cpp
int lo = 0, hi = (int)nums.size() - 1;
while (lo <= hi) {
    int mid = lo + (hi - lo) / 2;
    if (nums[mid] == target) return mid;
    if (nums[mid] < target) lo = mid + 1;
    else hi = mid - 1;
}
return lo;
```

## 为什么结束时 `lo` 就是插入位置

看循环的不变式。整个过程中始终成立：

- `lo` 左边的所有元素都 `< target`（每次执行 `lo = mid + 1` 时，`nums[mid] < target` 刚被验证过）
- `hi` 右边的所有元素都 `> target`

循环在 `lo > hi` 时结束，此时区间已经空了，两条不变式合起来就是：下标 `lo` 左边全部 `< target`，从 `lo` 开始全部 `> target`。这正是「把 target 插在 `lo` 处仍然有序」的定义。同时 `lo` 恰好等于 `hi + 1`（每次收缩都只跨一格，所以越过时不会跨过头），exercise 2 的输出就是这个事实。

**这个「循环结束后 `lo` 有什么含义」的分析，是所有二分题的通用做法。** 记不住某个变形怎么写时，就回到不变式上重推一遍，比背模板可靠。

## 三个细节

```cpp
int mid = lo + (hi - lo) / 2;
```
不写 `(lo + hi) / 2`。两个都接近 `INT_MAX` 时相加会溢出，这是一个在工业代码里真实存在过多年的 bug（JDK 的二分查找）。本题数据小，但形成习惯。

```cpp
int hi = (int)nums.size() - 1;
```
`size()` 返回 `size_t`（无符号）。空数组时 `size() - 1` 是 18446744073709551615 而不是 -1，循环会立刻越界读内存。凡是要对 `size()` 做减法，先转 `int`。

```cpp
if (nums[mid] == target) return mid;
```
本题元素互不相同，所以命中即可返回。有重复元素时「命中哪一个」是不确定的，那就要换成 #34 的边界写法。

## 复杂度

时间 O(log n)，空间 O(1)。

## 和 #34 模板的关系

其实 `searchInsert` 的答案就是 #34 里的 `lowerBound`：第一个 `>= target` 的位置。两个写法都对，闭区间版本多了一个提前返回。做完 #34 之后可以回来对照一下，能同时用两套模板写出同一个答案，说明模板真的懂了。

## exercise 答案要点

- ex1：上面的循环，结尾 `return -1`。
- ex2：同一个循环删掉命中分支，`return {lo, hi};`。观察到的规律：`lo` 是插入位置，`hi == lo - 1`。
