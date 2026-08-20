# 153 参考解讲解

做完题再看。

## 整体思路

答案是「断点后的第一个元素」，也就是数组里唯一一个位置。这类「找满足某性质的位置」的问题用收缩型二分：始终维持不变量 **最小值一定在 `nums[lo..hi]` 里**，每轮把区间砍掉一半而绝不砍掉答案，直到 `lo == hi`。

## 逐段说明

```cpp
int lo = 0, hi = (int)nums.size() - 1;
while (lo < hi) {
```
`hi` 取最后一个下标，循环条件是 `<`。退出时 `lo == hi`，区间恰好剩一个元素，它就是答案。注意这里没有「没找到」的出口，因为最小值必然存在。

```cpp
int mid = lo + (hi - lo) / 2;
if (nums[mid] > nums[hi]) lo = mid + 1;
else hi = mid;
```
- `nums[mid] > nums[hi]`：`mid` 落在前面那段大数里，断点还在 `mid` 右边，所以最小值在 `[mid+1, hi]`，`mid` 本身可以安全排除。
- 否则 `mid` 和 `hi` 已经处在同一段升序里，`mid` 右边不会再有更小的，最小值在 `[lo, mid]` —— **`mid` 自己仍是候选**，所以是 `hi = mid`，不是 `hi = mid - 1`。写成后者会把答案丢掉。

终止性：`mid` 是向下取整，所以 `mid < hi` 恒成立，`hi = mid` 一定让区间变短；另一支 `lo = mid + 1` 显然也变短。两支都在缩，不会死循环。

为什么和 `nums[hi]` 比而不和 `nums[lo]` 比：数组完全没被旋转时（`{11,13,15,17}`），`nums[mid] >= nums[lo]` 恒成立，和「旋转过、mid 落在前段」的情形长得一模一样，必须再加特判才能区分。而 `nums[mid] <= nums[hi]` 在未旋转时恒成立，恰好把区间往左收，答案自然落到下标 0，无需任何特判。

```cpp
return nums[lo];
```
题目要的是值不是下标。要下标就返回 `lo`。

## 复杂度

时间 O(log n)，空间 O(1)。

## 和第 33 题的关系

第 33 题（Search in Rotated Sorted Array）是在同一种数组里找某个具体的值，做法是「先判断哪半边是有序的，再看 target 是否落在那半边的范围内」。本题只找最小值，不需要 target，所以判断条件退化成一次比较。两题的共同点是：**旋转数组做二分时，任何一次都必须先确定 mid 落在哪一段。**

## exercise 答案要点

- ex1：`for (int i = 1; i < (int)a.size(); ++i) if (a[i-1] > a[i]) return i;` 末尾 `return 0;`
- ex2：`lo = 0, hi = (int)a.size();`（这里 `hi` 取 `size()`，因为答案可以是「末尾之后」），`a[mid] < target` 时 `lo = mid + 1` 否则 `hi = mid`，返回 `lo`。
- ex3：`return nums[mid] > nums[hi];`
