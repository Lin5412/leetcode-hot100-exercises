# 22 参考解讲解

做完题再看。

## 整体思路

暴力做法是枚举全部 2^(2n) 个括号串再用 exercise 1 的计数法过滤，能过但很蠢。正确做法是把「合法」的两条规则提前到生成的那一刻：只要一个前缀已经不可能补成合法串，就根本不生成它。

两条规则（exercise 1 得到的）翻译成前缀条件：
- 左括号还没用完才能放左括号：`open < n`
- 已闭合数少于已打开数才能放右括号：`close < open`

只要每一步都满足这两条，走到长度 `2n` 时一定是合法串，不需要再校验。

## 逐段说明

```cpp
function<void(int, int)> dfs = [&](int open, int close) {
    if ((int)cur.size() == 2 * n) { res.push_back(cur); return; }
```
终止条件必须是总长度到 `2n`。写成 `open == n` 会在右括号还没补完时就收答案。

```cpp
if (open < n)   { cur.push_back('('); dfs(open + 1, close); cur.pop_back(); }
if (close < open) { cur.push_back(')'); dfs(open, close + 1); cur.pop_back(); }
```
两个分支各自独立地 choose / explore / un-choose。注意两个 `if` 是并列的，不是 `else if` —— 大多数情况下两个分支都要走。

`cur.size()` 是 `size_t`，与 `2 * n` 这个 `int` 比较会触发 signed/unsigned 告警，转成 `(int)` 即可。

## 复杂度

叶子数就是答案数，即第 n 个卡特兰数 C(n) ≈ 4^n / (n^1.5 · sqrt(pi))，每个叶子拷贝一个长度 2n 的串。时间 O(C(n) · n)，额外空间 O(n)。由于剪枝，内部节点数与叶子数同阶，没有浪费。

## exercise 答案要点

- ex1：`int balance = 0;` 遍历，`'(' ? +1 : -1`，中途 `balance < 0` 立刻 `return false`，最后 `return balance == 0`。
- ex2：`return open < n;` 和 `return close < open;`，各一行。
- ex3：两个分支硬写，没有条件，终止条件 `(int)cur.size() == len`。产出 2^len 个串。
