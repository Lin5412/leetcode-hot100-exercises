# 5 参考解讲解

做完题再看。

## 整体思路

三句话（DP 的三件事）：

- 状态：`isPal[i][j]` = 「`s[i..j]` 是回文吗」，一个布尔。
- 转移：`isPal[i][j] = (s[i] == s[j]) && isPal[i+1][j-1]`，长度 ≤ 2 时后半项不存在，直接由 `s[i] == s[j]` 决定。
- 顺序：`isPal[i][j]` 依赖长度小 2 的格子，所以按长度从小到大填。

填表的同时顺手记住「目前见过的最长的那格」，最后 `substr` 切出来。

## 逐段说明

```cpp
int n = (int)s.size();
vector<vector<bool>> isPal(n, vector<bool>(n, false));
```
`size()` 是无符号的，和 `int` 比较会告警，所以一次性转成 `int` 再用。二维表用「n 个 `vector<bool>`，每个长度 n」构造，和第 51 题造棋盘是同一个构造函数。

`vector<bool>` 是 STL 里一个著名的特例：它按位压缩存储，`v[i]` 返回的不是 `bool&` 而是一个代理对象。日常读写没区别，但 `bool& r = v[i];` 这种写法编译不过。知道有这回事即可，本题用不到。

```cpp
for (int len = 1; len <= n; ++len) {
    for (int i = 0; i + len - 1 < n; ++i) {
        int j = i + len - 1;
```
外层枚举长度，内层枚举起点，`j` 由两者算出。循环条件 `i + len - 1 < n` 保证 `j` 不越界。

为什么不能写成最自然的 `for i` 升序、`for j` 升序？因为算 `isPal[i][j]` 时要读 `isPal[i+1][j-1]`，第 i+1 行还一格没填。改成 `i` 从 n-1 递减、`j` 从 i 递增也合法，理由相同：第 i+1 行此时已经整行填完。**填表顺序不是习惯问题，是依赖关系问题**——先写出依赖谁，顺序就是唯一确定的。

```cpp
if (s[i] != s[j]) {
    isPal[i][j] = false;
} else if (len < 3) {
    isPal[i][j] = true;
} else {
    isPal[i][j] = isPal[i + 1][j - 1];
}
```
三个分支就是转移加边界。`len < 3` 那一支是关键：长度 1（`i == j`）和长度 2（`j == i+1`）时，`i+1 > j-1`，中间根本没有子串，不能去读表。漏掉这一支是本题最常见的错误。

```cpp
if (isPal[i][j] && len > bestLen) {
    bestLen = len;
    bestStart = i;
}
```
用 `>` 而不是 `>=`，所以同长度时保留先遇到的那个。答案只用两个 int 记录位置，不在循环里构造字符串。

```cpp
return s.substr(bestStart, bestLen);
```
第二个参数是长度。`bestLen` 初值 0，即使 s 为空也能安全返回空串（本题保证 n ≥ 1，但习惯上要经得起空输入）。

## 复杂度

时间 O(n²)：表有 n²/2 格，每格 O(1)。空间 O(n²)。n = 1000 时表约 1e6 个 bool，`vector<bool>` 压位后约 125 KB，完全够用。

## 另一种解法：中心扩展（exercise 2）

```cpp
string longestPalindrome(string s) {
    int n = (int)s.size();
    int bestStart = 0;
    int bestLen = 0;
    for (int c = 0; c < n; ++c) {
        for (int d = 0; d < 2; ++d) {          // d = 0 奇数长度, d = 1 偶数长度
            int left = c;
            int right = c + d;
            while (left >= 0 && right < n && s[left] == s[right]) {
                --left;
                ++right;
            }
            int len = right - left - 1;
            if (len > bestLen) {
                bestLen = len;
                bestStart = left + 1;
            }
        }
    }
    return s.substr(bestStart, bestLen);
}
```

时间同样 O(n²)（每个中心最多扩 n 次），但额外空间只有 O(1)，代码也短。两种解法的取舍：DP 表能顺便回答「任意子串是不是回文」（分割回文串一类的题会用到），中心扩展只回答本题。

还有 O(n) 的 Manacher 算法，面试基本不会要求手写，知道名字即可。

## exercise 答案要点

- ex1：`while (i < j) { if (s[i] != s[j]) return false; ++i; --j; } return true;`；`cut` 是 `s.substr(i, j - i + 1)`。
- ex2：三个条件的顺序是先判边界再判字符，`return right - left - 1;`（循环退出时两端各多走了一步）。
- ex3：双重循环扫 `i <= j` 的格子，用 `>` 比较长度以保留最靠左的答案。
- ex4：`if (s[i] != s[j]) return false; if (j - i < 2) return true; return innerIsPal;`
- ex5：见上面的填表三分支，统计变量叫 `total`。"aaaa" 的答案是 10 = 4+3+2+1。
