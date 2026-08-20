# 53 参考解讲解

做完题再看。

## 整体思路

难点全在状态定义。

直觉状态「前 i 个元素的最大子数组和」是**推不动**的：从 `f(i-1)` 到 `f(i)` 需要知道那个最优子数组是不是正好顶到 i-1，而这条信息状态里没有。

加一个限制就活了：

> `best[i]` = 在所有**以下标 i 结尾**的子数组里，和的最大值。

以 i 结尾的子数组只有两种来源：把以 i-1 结尾的最优段往后延一格，或者从 i 自己另起一段。所以

```
best[0] = nums[0]
best[i] = max(best[i-1] + nums[i], nums[i])
```

这一步隐含了贪心的直觉：`best[i-1]` 一旦是负的，带着它只会拖累，不如从 i 重新开始。

代价是答案不在 `best[n-1]`，而是 `max(best[0..n-1])`。这就是这类「加结尾限制」状态定义的固定代价：状态可递推了，但最终答案要在所有状态上再取一次最值。

这个算法叫 Kadane 算法。

## 逐段说明

```cpp
int cur = nums[0];
int best = nums[0];
```
两个都从 `nums[0]` 起，不是从 0 起。全负数组（`[-3,-1,-2]`，答案 -1）就是专门卡这一点的。`cur` 是「以当前下标结尾的最大和」，`best` 是「见过的所有 `cur` 里最大的」。

```cpp
for (size_t i = 1; i < nums.size(); ++i) {
    cur = max(cur + nums[i], nums[i]);
    best = max(best, cur);
}
```
`cur` 就是滚动掉的那张表：`best[i]` 只依赖 `best[i-1]`，所以一个 `int` 足够，空间 O(n) → O(1)。`best` 顺手在同一趟里更新，省掉第二趟扫描。

循环变量用 `size_t` 和 `nums.size()` 同类型比较，避免有符号/无符号比较的警告。

## 复杂度

时间 O(n)，一趟。额外空间 O(1)。

## 关于 Follow-up 的分治解法

题目提到可以用分治：把数组从中间劈开，答案要么完全在左半、要么完全在右半、要么跨越中点。跨越中点的那一段可以从中点向左、向右各扫一次求出。递归式 T(n) = 2T(n/2) + O(n)，复杂度 O(n log n)，比 Kadane 差，写起来也麻烦得多，只有理解「分治怎么处理跨界情况」的教学价值。面试里说一句知道就行。

## exercise 答案要点

- ex1：`if (nums.empty()) return {};` 然后 `vector<int> best(nums.size()); best[0] = nums[0];`，循环从 1 开始跑 `best[i] = max(best[i-1] + nums[i], nums[i]);`。
- ex2：`int best = v[0]; for (int x : v) best = max(best, x); return best;`，或者 `return *max_element(v.begin(), v.end());`（注意前面那个 `*`，`max_element` 返回的是迭代器）。
