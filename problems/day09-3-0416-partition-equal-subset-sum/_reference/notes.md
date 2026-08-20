# 416 参考解讲解

做完题再看。

## 整体思路

三步：求总和 → 奇数直接返回 false → 在 `target = total/2` 上做 0/1 背包，问「能否凑出恰好 target」。

状态：`can[j] == true` 表示「用已经考虑过的那些数，存在一个子集和恰好为 j」。初值只有 `can[0] = true`（空集）。每读入一个数 `x`，就把「多了 x 这个选项」的影响刷进这张表。

## 逐段说明

```cpp
int total = 0;
for (int x : nums) total += x;
if (total % 2 != 0) return false;
int target = total / 2;
```
`nums[i] ≤ 100`、`n ≤ 200`，所以 total ≤ 20000，int 绰绰有余，不用担心溢出。奇数一票否决是唯一的提前返回。

```cpp
vector<bool> can(target + 1, false);
can[0] = true;
```
长度 target + 1（下标 0..target）。`can[0] = true` 是递推的锚点，漏掉这一行整张表恒假。

```cpp
for (int x : nums) {
    for (int j = target; j >= x; --j) {
        if (can[j - x]) can[j] = true;
    }
}
```
外层枚举物品，内层枚举容量。`if (can[j - x]) can[j] = true;` 等价于 `can[j] = can[j] || can[j - x];`，只是不会做无谓的写入。

内层**必须从大到小**。二维写法里这一行是 `next[j] = prev[j] || prev[j - x]`，右边读的是「x 出现之前」的那一行；压成一维之后，只有倒着走才能保证 `can[j - x]` 还没被本轮的 x 改过。正着走的话 `can[j - x]` 可能已经因为 x 而变 true，于是 x 被用了两次 —— 那是完全背包（#322 零钱兑换），不是本题。

下界写 `j >= x` 而不是 `j >= 0`，既避免了 `j - x` 越界，也省掉一个 if。

```cpp
return can[target];
```
表的含义直接就是答案，没有额外的读表步骤。

## 复杂度

时间 O(n · target)，n ≤ 200，target ≤ 10000，约 2×10^6 次基本操作。空间 O(target)。

`vector<bool>` 是特化的位压缩容器，10001 个 bool 只占约 1.2 KB；代价是它不是真正的 `bool` 数组（`bool& b = can[0];` 这种写法编译不过），本题用不到那些。想省事写 `vector<char>` 也完全可以。

## 一个常见但没必要的优化

有人会先判 `if (nums[i] > target) return false;`（单个元素超过一半就不可能）。本题的循环下界 `j >= x` 已经让这种元素自然不产生任何写入，不需要额外特判。

## exercise 答案要点

- ex1：`total % 2 != 0` 时返回 -1；注意「总和为偶数」只说明还没被否掉，不代表能分。
- ex2：`next[j] = prev[j] || (j >= item && prev[j - item]);`，`j >= item` 的短路判断要放在读 `prev[j - item]` 前面。
- ex3：`for (int j = (int)can.size() - 1; j >= item; --j) if (can[j - item]) can[j] = true;`。测试里 `[1,0,0,0,0]` 加物品 2 的那条断言，就是专门用来抓「循环写反方向」的：正序会得到 `[1,0,1,0,1]`，把一个 2 用成了两个。
