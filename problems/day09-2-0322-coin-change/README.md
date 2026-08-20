# 322. Coin Change

- 难度 Medium | 分组 Dynamic Programming | 第 9 天第 2 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/coin-change/

> #139、#152、#198、#279、#300、#322 这六道全是一维 DP。**先做 [279 完全平方数](../day08-5-0279-perfect-squares/README.md)**：本题和它是同一个模子，那道 README 讲了这个模子怎么来的，这里只讲不同的地方。

## 题意

给硬币面额数组 `coins`（每种无限多）和金额 `amount`，问凑出 `amount` 最少要几枚硬币；凑不出返回 `-1`。`coins.length <= 12`，`coins[i] <= 2^31 - 1`，`0 <= amount <= 1e4`。

## 和 279 的对照

| | 279 完全平方数 | 322 零钱兑换（本题） |
|---|---|---|
| 状态 | `best[i]` = 凑出 i 最少几个平方数 | `best[i]` = 凑出 i 最少几枚硬币 |
| 可选的"最后一步" | 所有 `q = k*k <= i` | 所有 `c <= i` 的硬币 |
| 边界 | `best[0] = 0` | `best[0] = 0` |
| 顺序 | i 从 1 到 n | i 从 1 到 amount |
| 有没有凑不出的格子 | **没有**（1 是平方数） | **有**，比如 `coins = {2}` 凑不出 3 |
| 答案 | `best[n]` | `best[amount]`，还要翻译成 -1 |

所以本题真正新增的只有一件事：**"凑不出"这个状态要在表里有个值**。

## 这道题的新东西：哨兵值

直觉会写 `INT_MAX` 表示凑不出。这是个陷阱：转移里要写 `best[i - c] + 1`，而 `INT_MAX + 1` 溢出成 `INT_MIN`——一个**极负**的数，它会赢下每一次 `min`，把后面整张表悄悄污染掉。（有符号溢出还是 UB，编译器可以做出更离奇的事。）

换一个有限、又肯定大过所有真答案的哨兵：

```
sentinel = amount + 1
```

因为最多也就用 `amount` 枚面值为 1 的硬币，任何真答案都 `<= amount`。最后 `best[amount] > amount` 就说明没被填过，返回 -1。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_greedy_fails` | **故意写错的算法**：贪心「先用最大面额」。`coins = {1, 3, 4}`、`amount = 6` 时贪心给 3 枚，正解是 2 枚（3+3）。写一遍，看着断言把错数打出来，就不会再想着交贪心解 |
| `ex2_sentinel_and_answer` | 哨兵值：为什么不用 `INT_MAX`、转移里怎么跳过不可达的前格、最后怎么把 `best[amount]` 翻译成 `-1`（三目运算符） |

本题 = 279 的表 + ex2 的哨兵与翻译。

## 操作步骤

1. 按 ex1 → ex2 的顺序填 `exercises/`，每个跑 `.\tools\run.ps1 322 ex1`（ex2 同理）。
2. 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 322 solution`。
3. 通过后把 `class Solution { ... };` 粘到 LeetCode 提交。

## 复杂度目标

时间 O(amount × coins.length)，最坏 1e4 × 12 = 1.2e5；空间 O(amount)。

## 易错点

- 别用 `INT_MAX` 当"不可达"。用 `amount + 1`。
- `if (c > i) continue;` 这个守卫必不可少：面额可以大到 2^31 - 1，`best[i - c]` 会是负下标。
- `amount == 0` 时答案是 0，不是 -1。表只有一格，循环一次都不跑，`best[0] = 0` 直接就是答案。
- 最后返回的是 `best[amount] > amount ? -1 : best[amount]`，别忘了这一步翻译。
- 三目运算符的写法：`条件 ? 真时的值 : 假时的值`，整个是一个表达式。

## 卡住了

DP 卡住时先回答三个问题：状态是什么？这一格从哪一格来？为什么这个填表顺序合法？答不上来的那一条就是卡点。

