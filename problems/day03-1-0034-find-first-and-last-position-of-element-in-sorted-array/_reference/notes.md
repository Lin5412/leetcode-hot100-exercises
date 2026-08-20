# 34 参考解讲解

做完题再看。

## 整体思路

有重复元素时不要找「值在哪」，要找「边界在哪」。两个边界函数就够了：

- `lowerBound(target)`：第一个 `>= target` 的下标，把数组切成 `< target | >= target`
- `upperBound(target)`：第一个 `> target` 的下标，把数组切成 `<= target | > target`

target 占据的正好是半开区间 `[lowerBound, upperBound)`，首末下标、出现次数、存不存在，全都从这两个数读出来。

## 逐段说明

```cpp
int lo = 0, hi = (int)nums.size();
while (lo < hi) {
    int mid = lo + (hi - lo) / 2;
    if (nums[mid] < target) lo = mid + 1;
    else hi = mid;
}
return lo;
```
半开区间模板。不变式是「答案在 `[lo, hi]` 里」，循环把区间缩成一个点，所以没有「找不到」的分支，返回值一定合法（可能等于 `n`）。

两条收缩规则是**不对称**的，这是模板的全部诀窍：`nums[mid] < target` 说明 `mid` 一定不是答案，可以越过去；否则 `mid` 有可能就是答案，只能收到 `hi = mid`，不能减 1。把它写成 `hi = mid - 1` 会丢掉答案本身；把另一边写成 `lo = mid` 则会在区间剩两个元素时死循环。

`upperBound` 只把 `<` 改成 `<=`：这样等于 target 的位置也被判定为「太小」，边界就推到了最后一个 target 的右边。

```cpp
int first = lowerBound(nums, target);
if (first == (int)nums.size() || nums[first] != target) return {-1, -1};
int last = upperBound(nums, target) - 1;
return {first, last};
```
`lowerBound` 只保证「第一个不小于 target 的位置」，它可能越界、也可能指向一个更大的值，所以必须验一次。两个条件的顺序不能反：先确认下标合法，再取值。C++ 的 `||` 是短路的，写对顺序就不会越界。

`return {-1, -1};` 是用花括号直接构造返回值 `vector<int>`，比先建一个具名变量再 return 短。

## 复杂度

两次二分，时间 O(log n)，空间 O(1)。

## 标准库里已经有了

```cpp
int first = (int)(lower_bound(nums.begin(), nums.end(), target) - nums.begin());
int last  = (int)(upper_bound(nums.begin(), nums.end(), target) - nums.begin()) - 1;
```

`lower_bound` / `upper_bound` 在 `<algorithm>` 里，返回的是迭代器，减去 `begin()` 得到下标。前提是区间已按同一规则有序。以后遇到「找边界」直接用它们，但手写的能力要留着 —— 很多题需要的是「第一个满足某个自定义条件的位置」，那时标准库就套不上了。

## exercise 答案要点

- ex1：`hi` 初值 `(int)nums.size()`，循环 `lo < hi`，`nums[mid] < target` 时 `lo = mid + 1`，否则 `hi = mid`。
- ex2：完全一样，比较改成 `nums[mid] <= target`。
