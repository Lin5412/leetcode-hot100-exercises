# 322 参考解讲解

做完题再看。

## 整体思路

和 279 是同一个模子：

- 状态：`best[i]` = 「凑出金额 i 最少需要几枚硬币」，表按**金额**编号，长度 `amount + 1`。
- 转移：`best[i] = 1 + min(所有面额 c <= i 且 best[i-c] 可达 的 best[i-c])`，即枚举最后一枚硬币。
- 边界与顺序：`best[0] = 0`；i 从 1 到 amount 递增。

唯一新增的一件事：本题存在**凑不出**的金额，表里得给它一个值。

## 哨兵值：为什么不能用 INT_MAX

转移里要写 `best[i - c] + 1`。如果不可达用 `INT_MAX` 表示，那么 `INT_MAX + 1` 溢出成 `INT_MIN`——一个极负的数。它会赢下之后每一次 `min`，于是"凑不出"被伪装成"只要负几十亿枚硬币"，整张表从这里开始全废。有符号整数溢出还是未定义行为，开了 `-O2` 的编译器可以据此做出更离谱的优化。

换成有限的哨兵：

```cpp
int sentinel = amount + 1;
```

任何真答案都不会超过 `amount`（最坏是 `amount` 枚面值 1 的硬币），所以 `amount + 1` 一定大过所有真答案，而 `sentinel + 1` 仍然是个小整数，加一加二都不会溢出。

## 逐段说明

```cpp
vector<int> best(amount + 1, sentinel);
best[0] = 0;
```
全表先填哨兵，再把第 0 格改成 0。`amount == 0` 时表只有一格，下面的循环一次都不跑，直接返回 0——这就是题面第三个样例。

```cpp
for (int i = 1; i <= amount; ++i) {
    for (int c : coins) {
        if (c > i) continue;
        if (best[i - c] == sentinel) continue;
        if (best[i - c] + 1 < best[i]) best[i] = best[i - c] + 1;
    }
}
```
`if (c > i) continue;` 不能省：面额可以大到 2^31 - 1，`best[i - c]` 会是负下标，直接读进 `vector` 的界外内存。

`if (best[i - c] == sentinel) continue;` 是"不要在不可达的格子上继续搭"。有了 `sentinel = amount + 1` 之后这句其实可以省掉（`sentinel + 1` 仍然大过任何真答案，永远赢不了 `min`），但写出来意图更清楚，代价为零。

```cpp
if (best[amount] > amount) return -1;
return best[amount];
```
最后这步翻译不能忘。写成三目也一样：`return best[amount] > amount ? -1 : best[amount];`——`条件 ? 真值 : 假值`，整体是一个表达式。

## 复杂度

时间 O(amount × coins.length)，最坏 1e4 × 12 = 1.2e5。空间 O(amount)。

## 为什么贪心不行（exercise 1）

`coins = {1, 3, 4}`、`amount = 6`：贪心先拿 4，剩 2 只能拿两个 1，共 3 枚；正解是 3+3 = 2 枚。更狠的例子是 `coins = {3, 4}`、`amount = 6`：贪心拿了 4 之后剩 2 无路可走，直接报"凑不出"，而 6 明明等于 3+3。

现实里的人民币、美元面额是所谓 canonical 系统，贪心恰好总是对的，所以这个错误很有欺骗性。题目允许任意面额，就必须枚举每一种"最后一枚"。

## 和 279 的对照

| | 279 | 322 |
|---|---|---|
| 可选的最后一步 | `k*k <= i` | `c <= i`，c 来自 coins |
| 不可达 | 不存在（1 是平方数） | 存在，用哨兵 `amount + 1` |
| 初值 | `INT_MAX` 也安全 | 必须用有限哨兵 |
| 返回 | `best[n]` | `best[amount]` 再翻译成 -1 |

两题都是**完全背包**：物品（平方数 / 硬币）可以重复使用，所以 `best[i - c]` 里天然允许再用一次 c，不需要任何额外维度。#416 是 0/1 背包——每件物品最多用一次，遍历方式就要变，到时候对照着看。

## exercise 答案要点

- ex1：`sort(coins.begin(), coins.end());` 后从末尾往前 `used += amount / c; amount %= c;`，最后 `if (amount > 0) return -1;`。注意 `(int)coins.size() - 1`，不转 int 的话 `size()` 是无符号的，空容器时 `0 - 1` 会变成天文数字。
- ex2：`cellFromCoins` 用 `res = sentinel` 起手，两个 `continue` 守卫，`res = min(res, best[i - c] + 1)`；`finalAnswer` 就是 `best[amount] > amount ? -1 : best[amount]`。
