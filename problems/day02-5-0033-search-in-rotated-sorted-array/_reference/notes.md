# 33 参考解讲解

做完题再看。

## 整体思路

二分能成立的前提不是「数组有序」，而是「每一步都能确定答案在哪一半」。旋转数组虽然整体无序，但以任意 `mid` 切开后，两半里至少有一半是完整升序的（断点只有一个，只能落在一边）。有序的那一半，值域就是它的两个端点，于是能 O(1) 判断 target 在不在里面。判断出来了，就照常砍掉一半。

## 逐段说明

```cpp
int lo = 0, hi = (int)nums.size() - 1;
while (lo <= hi) {
    int mid = lo + (hi - lo) / 2;
    if (nums[mid] == target) return mid;
```
和 #35 一模一样的闭区间模板。先单独比 `mid`，后面两个分支就都可以把 `mid` 排除掉。

```cpp
    if (nums[lo] <= nums[mid]) {
        if (nums[lo] <= target && target < nums[mid]) hi = mid - 1;
        else lo = mid + 1;
```
左半 `[lo, mid]` 有序。它的值域是 `[nums[lo], nums[mid]]`，target 落在其中就往左，否则往右。右端写成 `<`（开区间）是因为 `nums[mid] == target` 已经在上面返回过了，写 `<=` 也不会错，但会让人怀疑是不是漏了什么。

用 `<=` 判断有序很关键：当区间缩到 `lo == mid` 时，「一个元素的区间」必须算有序，否则会走进错误分支。

```cpp
    } else {
        if (nums[mid] < target && target <= nums[hi]) lo = mid + 1;
        else hi = mid - 1;
    }
```
对称的另一半。右半 `[mid, hi]` 有序，值域 `[nums[mid], nums[hi]]`，这次是左开右闭。

四个分支的结构值得记住：**两个方向 × 「在有序半边里 / 不在」**，写完自己对照一下有没有把某一条的方向写反。

## 复杂度

时间 O(log n)：每一步区间都恰好减半。空间 O(1)。

## 如果值可以重复呢

那就是 LeetCode 81 题。`nums[lo] == nums[mid] == nums[hi]` 时无法判断哪半有序（比如 `[1,1,1,0,1]`），只能 `++lo` 退一步，最坏退化成 O(n)。本题保证元素互不相同，不用考虑。

## exercise 1 的那个比较为什么用右端

找最小值时比较 `nums[mid]` 与 `nums[hi]`：

- `nums[mid] > nums[hi]`：`mid` 还在前面那段高值区，最小值严格在右边 → `lo = mid + 1`
- 否则：`mid` 已经在后面那段，或这一段本来就有序，最小值可能就是 `mid` → `hi = mid`

换成和 `nums[lo]` 比就有盲区：完全没旋转的数组也满足 `nums[mid] >= nums[lo]`，无法据此判断方向。这个「和哪一端比」的选择在旋转数组类题目里反复出现（#153 就是 exercise 1 本身）。

## exercise 答案要点

- ex1：`lo < hi` 的循环，`nums[mid] > nums[hi]` 时 `lo = mid + 1`，否则 `hi = mid`，返回 `lo`。
- ex2：`return nums[lo] <= nums[mid];` 和 `return low <= target && target <= high;`。
