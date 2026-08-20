# 121 参考解讲解

做完题再看。

## 整体思路

把「选一对 (买日, 卖日)」换成「固定卖日，问买日该选哪天」。卖日固定为 i 时，买日显然选 `prices[0..i]` 中最小的那天，这个最小值可以在扫描过程中 O(1) 维护。于是两个累加器一遍扫完。

## 逐段说明

```cpp
int lowest = INT_MAX;
int best = 0;
```
两个累加器的起手值方向相反，而且各自有含义：`lowest = INT_MAX` 表示「还没见过任何价格，任何价格都比它低」；`best = 0` 表示「什么都不做的利润是 0」，这一个初值就替代了题目里「亏损时返回 0」的特判。

```cpp
for (int p : prices) {
    lowest = min(lowest, p);
    best = max(best, p - lowest);
}
```
先更新 `lowest` 再算利润，看起来像是「当天买当天卖」，但那种情况差值恰好是 0，永远不会让 `best` 变坏，所以不影响答案。反过来先算利润再更新 `lowest` 也对，只是第一天要小心 `lowest` 还是 `INT_MAX`（`p - INT_MAX` 会溢出成正数，这是个真实的坑）。参考解的顺序把这个坑绕开了。

范围 for `for (int p : prices)` 在这里够用，因为答案只要利润不要日期。若要顺带返回买卖的日期，就得换成下标循环并额外记两个下标。

## 复杂度

时间 O(n)，空间 O(1)。

## 和 DP 的关系

本题也可以写成 DP：`hold[i]` = 第 i 天结束时手上有股票的最大收益，`free[i]` = 手上没股票的最大收益。转移是 `hold[i] = max(hold[i-1], -prices[i])`、`free[i] = max(free[i-1], hold[i-1] + prices[i])`，最后取 `free[n-1]`。展开后会发现 `hold` 就是 `-lowest`，`free` 就是 `best`——贪心解正是这个 DP 压缩掉状态数组的样子。DP 组的题练的就是这套写法，两边对照着看一遍很值。

## exercise 答案要点

- ex1：`int lowest = INT_MAX;` 起手，循环里 `lowest = min(lowest, x); out.push_back(lowest);`。
- ex2：`int best = 0;` 起手，`best = max(best, a[i] - b[i]);`。初值 0 就是「负的差不算数」这条规则的全部实现。
