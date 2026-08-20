# 198 参考解讲解

做完题再看。

## 整体思路

三句话：

- 状态：`best[i]` = 「只看前 i+1 家房子时，能抢到的最大金额」。注意它是**子问题的答案**，不是"抢了第 i 家的收益"。
- 转移：`best[i] = max(best[i-1], best[i-2] + nums[i])`。站在第 i 家只有两条路：不抢（沿用 `best[i-1]`），或者抢（那第 i-1 家就废了，只能接 `best[i-2]`）。
- 边界与顺序：`best[0]`、`best[1]` 没有前两格可依赖，手填；转移只读更小的下标，所以 i 从小到大填。

答案是 `best[n-1]`，因为状态说的就是"前 n 家的最优解"。

## 逐段说明

```cpp
int n = (int)nums.size();
if (n == 0) return 0;
if (n == 1) return nums[0];
```
`size()` 是无符号的，一次性转成 `int` 再用，避免后面每次比较都告警。两个守卫必须在碰 `nums[1]` 之前，否则单元素输入直接越界。

```cpp
vector<int> best(n, 0);
best[0] = nums[0];
best[1] = max(nums[0], nums[1]);
```
`best[1]` 是 `max(nums[0], nums[1])` 而不是 `nums[1]`：两家相邻，只能抢一家，当然抢富的。这一格写错，后面全部往下错。

```cpp
for (int i = 2; i < n; ++i) {
    best[i] = max(best[i - 1], best[i - 2] + nums[i]);
}
return best[n - 1];
```
从 2 开始，因为 0 和 1 已经手填过。循环体就是那句转移，一行。

## 复杂度

时间 O(n)：n 格，每格 O(1)。空间 O(n)。n ≤ 100，随便写。

## 另一种写法：滚动变量（exercise 4）

转移只读 `best[i-1]` 和 `best[i-2]`，其余格子填完就再也不看了，所以整张表可以换成两个 int：

```cpp
int rob(vector<int>& nums) {
    int n = (int)nums.size();
    if (n == 0) return 0;
    if (n == 1) return nums[0];
    int twoBack = nums[0];
    int oneBack = max(nums[0], nums[1]);
    for (int i = 2; i < n; ++i) {
        int here = max(oneBack, twoBack + nums[i]);
        twoBack = oneBack;
        oneBack = here;
    }
    return oneBack;
}
```

时间不变，空间 O(n) → O(1)。两句赋值的顺序不能反：先用第三个变量 `here` 接住新值，再把 `oneBack` 挪给 `twoBack`。这跟"交换两个变量要用临时变量"是同一件事。

面试里这个改写几乎是标配追问，但**永远先写表版本**：表版本可以整个打印出来对照手算结果，滚动版本出错时什么都看不到。

## 另一种状态（了解即可）

也可以开两条线：`rob[i]` = 抢了第 i 家的最大收益，`skip[i]` = 没抢第 i 家的最大收益。

```
rob[i]  = skip[i-1] + nums[i]
skip[i] = max(rob[i-1], skip[i-1])
```

答案 `max(rob[n-1], skip[n-1])`。它和上面的单表写法等价（`best[i] = max(rob[i], skip[i])`），但要维护两张表。之所以本题用单表，是因为"前 i 家的最优解"这一句已经足够，不必再区分最后一家的状态。**能用一句话说清的状态就别拆成两句**，这是设计状态的第一条经验。

## exercise 答案要点

- ex1：`best[0] = nums[0];` 之后 `for (int i = 1; i < n; ++i) best[i] = max(best[i-1], nums[i]);`；`answerOf` 先 `if (best.empty()) return 0;` 再 `return best.back();`。
- ex2：一行 `return max(oneBack, twoBack + money);`。
- ex3：守卫在前，`n == 0` 返回 `(0, 0)`，`n == 1` 返回 `(nums[0], nums[0])`，否则 `(nums[0], max(nums[0], nums[1]))`。
- ex4：`int here = cost[i] + min(twoBack, oneBack);` 然后 `twoBack = oneBack; oneBack = here;`，循环后 `return oneBack;`。
