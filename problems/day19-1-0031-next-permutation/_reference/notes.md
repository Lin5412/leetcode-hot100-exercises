# 31 参考解讲解

做完题再看。

## 整体思路

要在字典序上「刚好大一点」，改动就要尽量靠右。

从右往左扫，设最后一个满足 `nums[i] < nums[i+1]` 的下标是 `p`（pivot）。按定义，`nums[p+1..n-1]` 这段后缀是不上升的，也就是这几个数能摆出的**最大**排列——在它内部怎么换都只会变小。所以想变大就必须动到 `nums[p]`。

要变大且变得最少：`nums[p]` 应该换成后缀里**比它大的最小值**。因为后缀不上升，从右往左第一个大于 `nums[p]` 的元素就是这个值，一次扫描搞定。

交换之后，后缀里的元素集合变了但**仍然不上升**（换进去的那个数介于左右邻居之间），也就是仍然是最大排列。而前缀既然已经变大了，后缀就该取最小排列，于是整段反转即可，不用排序。

`p == -1` 表示整个数组不上升，已经是最大排列，题目要求回到升序。这时 `p + 1 == 0`，反转整个数组，不上升变成不下降，正好是升序。所以不需要写特判分支。

## 逐段说明

```cpp
int n = (int)nums.size();
int pivot = -1;
for (int i = n - 2; i >= 0; --i) {
    if (nums[i] < nums[i + 1]) { pivot = i; break; }
}
```
`size()` 返回 `size_t`（无符号），必须先转 `int`，否则 `i >= 0` 恒真、且 `size() - 2` 在长度为 1 时会变成巨大的正数。从右往左扫，第一个命中的就是「最后一个上升位」。

```cpp
if (pivot >= 0) {
    for (int j = n - 1; j > pivot; --j) {
        if (nums[j] > nums[pivot]) { swap(nums[pivot], nums[j]); break; }
    }
}
```
后缀不上升 ⇒ 越往右越小 ⇒ 从右往左第一个大于 `nums[pivot]` 的就是「比它大的最小值」。注意是严格大于：相等的元素换过去等于没换，`[1,1,5]` 这类用例就靠这一点。

```cpp
reverse(nums.begin() + pivot + 1, nums.end());
```
`reverse` 取半开区间 `[first, last)`。`pivot == -1` 时这就是 `reverse(begin(), end())`。

## 复杂度

时间 O(n)：三次扫描（找 pivot、找替换者、反转）。额外空间 O(1)。

用 `sort(nums.begin() + pivot + 1, nums.end())` 代替 `reverse` 结果也对，但白白多了个 log n，且掩盖了「后缀一定不上升」这个关键性质。

## exercise 答案要点

- ex1：`for (int i = (int)v.size() - 2; i >= 0; --i) if (v[i] < v[i+1]) return i;` 最后 `return -1;`。
- ex2：`for (int j = (int)v.size() - 1; j > pivot; --j) if (v[j] > v[pivot]) return j;`。函数结尾要补一个 `return pivot + 1;`，否则 g++ 会报「控制流可能走到函数末尾」的警告。
- ex3：`swap(v[i], v[j]);` 与 `reverse(v.begin() + from, v.end());`。`from == v.size()` 时是空区间，`reverse` 什么都不做，不需要特判。
