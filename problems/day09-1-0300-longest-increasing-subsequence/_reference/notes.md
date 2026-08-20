# 300 参考解讲解

做完题再看。

## 整体思路

三句话：

- 状态：`len[i]` = 「**恰好以下标 i 结尾**的最长严格递增子序列的长度」。和 152 同型。
- 转移：`len[i] = 1 + max(所有 j < i 且 nums[j] < nums[i] 的 len[j])`；没有这样的 j 时是 1。
- 边界与顺序：整张表初值全 1（每个元素自成一条长度 1 的子序列）；i 从左到右。

答案是**全表最大值**，不是 `len[n-1]`。

## 逐段说明

```cpp
vector<int> len(n, 1);
int best = 1;
```
初值 1 同时充当了边界：`len[0]` 没有任何 j 可选，它就该是 1，而全 1 的初值已经把这件事说完了，不需要单独一行去写 `len[0] = 1`。

```cpp
for (int i = 1; i < n; ++i) {
    for (int j = 0; j < i; ++j) {
        if (nums[j] < nums[i] && len[j] + 1 > len[i]) {
            len[i] = len[j] + 1;
        }
    }
    best = max(best, len[i]);
}
```
两个条件：`nums[j] < nums[i]` 保证接上去仍然递增（**严格**，所以是 `<` 不是 `<=`，否则 `[7,7,7]` 会答 3）；后一个条件只是"比现有的好才更新"，写成 `len[i] = max(len[i], len[j] + 1);` 完全一样。

内层不能提前 `break`：最优的前一项不一定离得近。`nums = [1, 2, 3, 0, 4]` 算 `len[4]` 时，最近的 j = 3 只给 1，真正有用的是 j = 2 给的 3。

`best` 在每格算完后更新。**答案不是最后一格**——`[1, 2, 3, 0]` 的 `len` 是 `[1, 2, 3, 1]`，最后一格是 1，答案是 3。这是"以 i 结尾"型状态的固定代价，152 也一样。

## 复杂度

时间 O(n²)：每格回扫全部前格。n = 2500 时约 3.1e6 次比较（只算 j < i 的一半），稳过。空间 O(n)。

## Follow up：O(n log n) 的解法

先把 O(n²) 写对再看这一段。这个解法的数组含义和上面的 `len` 完全不是一回事，混起来只会两边都糊。

维护一个数组 `tails`，含义是：

> `tails[k]` = 「所有长度为 k+1 的递增子序列中，最小的那个结尾值」

它有两条性质：一是 `tails` 一定严格递增（长度更长的子序列，结尾不可能更小）；二是 `tails.size()` 就是当前见过的最长长度。

扫描每个 `x`：在 `tails` 里找第一个 `>= x` 的位置。找不到就把 `x` 追加到末尾（最长长度 +1）；找到就把那一格**替换**成 `x`（同样长度，结尾更小，以后更容易接）。因为 `tails` 有序，这个查找可以二分。

```cpp
int lengthOfLIS(vector<int>& nums) {
    vector<int> tails;
    for (int x : nums) {
        auto it = lower_bound(tails.begin(), tails.end(), x);
        if (it == tails.end()) {
            tails.push_back(x);
        } else {
            *it = x;
        }
    }
    return (int)tails.size();
}
```

`lower_bound(first, last, x)` 返回区间里**第一个不小于 x** 的位置（第 34 题练过），没有就返回 `last`。时间 O(n log n)，空间 O(n)。

两个必须记住的点：

- **`tails` 不是那条子序列本身**。`nums = [2, 5, 3]` 结束时 `tails = [2, 3]`，而真正的最长子序列是 `[2, 5]` 或 `[2, 3]`——长度对，内容未必对。要还原序列还是得用 O(n²) 版本的表（exercise 3 的做法），或者额外记录每个元素被放进 `tails` 时的下标。
- 求**非严格**递增（允许相等）时，把 `lower_bound` 换成 `upper_bound` 即可。这个小改动是这类题最常见的追问。

## exercise 答案要点

- ex1：`if (nums[i] > nums[i-1]) ++run; else run = 1;`，每步 `best = max(best, run)`。连续段版本只看前一格，所以能做到 O(1) 空间；子序列版本做不到。
- ex2：`int res = 1;` 打底，`for (int j = 0; j < i; ++j) if (nums[j] < nums[i] && len[j] + 1 > res) res = len[j] + 1;`。
- ex3：先扫出 `len` 最大的下标（用 `>` 比较，取第一个），把它的值放进结果；然后 `want = len[at] - 1`，从 `at - 1` 往左找第一个 `len[j] == want && nums[j] < nums[at]` 的 j，接上、`at = j`、`--want`；最后 `reverse(out.begin(), out.end())`。两个条件都要，只比长度会挑到一个数值太大的元素。
