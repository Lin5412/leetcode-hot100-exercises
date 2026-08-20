# 131 参考解讲解

做完题再看。

## 整体思路

递归携带的状态只有一个：下一段从哪个下标开始，记作 `start`。

```
dfs(start):
    start == n            -> 整个串切完了，收下 cur 的一份副本
    end 从 start 到 n-1   -> 试着让这一段是 s[start..end]
        不是回文就跳过
        cur 加上这一段 / 递归到 end + 1 / cur 弹出
```

和 #17 唯一的区别是「每层的选项」变了：#17 是「这一位填哪个字母」，本题是「这一段有多长」。choose / explore / un-choose 三段式一模一样。

## 逐段说明

```cpp
int n = (int)s.size();
```
全程用 `int` 做下标，避免 `end - start + 1` 在无符号数上下溢成天文数字。`size()` 是无符号的，凡是要做减法就先转 `int`，这个习惯以后每天都用得上。

```cpp
for (int end = start; end < n; ++end) {
    if (!isPal(s, start, end)) continue;
    cur.push_back(s.substr(start, end - start + 1));
    dfs(end + 1);
    cur.pop_back();
}
```
`end` 是这一段的最后一个下标（闭区间），所以长度是 `end - start + 1`，下一段从 `end + 1` 开始。`continue` 就是剪枝：这一段不是回文，那么所有以它开头的切法都不用看了。

```cpp
bool isPal(const string& s, int lo, int hi) {
    while (lo < hi) {
        if (s[lo] != s[hi]) return false;
        ++lo;
        --hi;
    }
    return true;
}
```
传下标而不是传子串，是为了不为「看一眼」而拷贝一份字符串。`lo` 和 `hi` 是按值传的形参，函数里随便改不会影响调用方，所以可以直接拿它们当游标用。

```cpp
res.push_back(cur);
```
存的是 `cur` 的副本，所以之后的 `pop_back` 不会破坏已经收下的答案。和 #17 是同一个道理。

## 复杂度

时间 O(n · 2^n)：`2^(n-1)` 种切法，每种切法拷贝结果和判回文都是 O(n) 量级。空间 O(n) 的递归栈加 `cur`（不计返回值）。

## 可以做但不必做的优化

每次 `isPal` 都是 O(n) 的重复计算。可以先用 DP 预处理一张表：

```cpp
vector<vector<bool>> pal(n, vector<bool>(n, false));
for (int lo = n - 1; lo >= 0; --lo)
    for (int hi = lo; hi < n; ++hi)
        pal[lo][hi] = (s[lo] == s[hi]) && (hi - lo < 2 || pal[lo + 1][hi - 1]);
```

递推的方向是「短的先算」，所以 `lo` 倒着走。之后判回文就是 O(1) 查表。n ≤ 16 时完全不需要，但这个「区间 DP 的表怎么填」的套路后面会再见到。

## exercise 答案要点

- ex1：`s.substr(lo, hi - lo + 1)`；`pieces` 里让 `end` 从 `start` 跑到 `n - 1`，`start >= n` 时循环一次都不进，自然返回空。
- ex2：`while (lo < hi)`，不等就 `return false`，走完 `return true`。
- ex3：和参考解完全一样，只是没有那行 `if (!isPal(...)) continue;`。
