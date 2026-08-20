# 121. Best Time to Buy and Sell Stock

- 难度 Easy | 分组 Greedy | 第 10 天第 5 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/best-time-to-buy-and-sell-stock/

## 题意

`prices[i]` 是第 i 天的股价。只允许买一次、卖一次，且必须先买后卖。求最大利润；如果怎么操作都亏，返回 0。

## 关键量：历史最低价

枚举「卖出日」而不是枚举「买入卖出对」。如果决定第 i 天卖，那买入日一定选 `prices[0..i-1]` 里最便宜的那天——这就是**历史最低价** `lowest`，一个只会变小的累加器。于是：

```
第 i 天卖出的最好利润 = prices[i] - (前 i 天里的最低价)
答案 = 对所有 i 取最大，且不低于 0
```

一次扫描里同时维护两个累加器：`lowest` 只会变小，`best` 只会变大。O(n) 时间、O(1) 空间。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_running_min` | 历史最低价：`lowest = min(lowest, x);`，以及用 `INT_MAX` 给最小值累加器起手 |
| `ex2_max_elementwise_gap` | 逐位相减取最大差，并用「初值设成 0」来实现「亏就不做」 |

两个 exercise 合起来其实是**两遍扫描**的解法（先算出每天的历史最低价数组，再逐位相减）。写 `solution.cpp` 时把它们并进同一个循环，就是标准写法。两遍写法也是 O(n)，先写出来再合并完全可以。

## 操作步骤

1. 依次填 `exercises/` 下的 TODO，每个跑 `.\tools\run.ps1 121 ex1`（ex2 同理）。
2. 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 121 solution`。
3. 通过后把 `class Solution { ... };` 粘到 LeetCode 提交。

## 复杂度目标

时间 O(n)，额外空间 O(1)。n 最大 10^5，O(n²) 的暴力枚举会 TLE。

## 易错点

- 循环体内**先更新 `lowest` 再算利润**是安全的：`prices[i] - lowest` 此时最坏也是同一天买卖，差值为 0，不会算出负利润，也不会用到「未来的」低价。顺序反过来同样对，但要自己想清楚为什么。
- `best` 的初值必须是 0（代表「不交易」），不是 `INT_MIN`；`lowest` 的初值是 `INT_MAX`。两个累加器的起手值方向相反，别写反。
- 局部变量别叫 `min` / `max`，会撞 `std::min` / `std::max`。用 `lowest` / `best`。
- 只有一天的数组答案是 0。

## 卡住了

别直接翻 `_reference/`。

