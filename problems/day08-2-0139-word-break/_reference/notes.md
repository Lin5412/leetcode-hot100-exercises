# 139 参考解讲解

做完题再看。

## 整体思路

三句话：

- 状态：`ok[i]` = 「`s` 的前 i 个字符能否被切成词典里的词」。表按**长度**编号，一共 `n + 1` 格。
- 转移：`ok[i] = 存在 j < i 使得 ok[j] 且 s[j..i-1] 是一个词`。也就是枚举**最后一段**从哪里开始。
- 边界与顺序：`ok[0] = true`（空前缀切成 0 个词），i 从 1 到 n 递增填（转移只读下标更小的格）。

答案是 `ok[n]`。

## 逐段说明

```cpp
unordered_set<string> dict(wordDict.begin(), wordDict.end());
```
迭代器对构造：任何 STL 容器都有这个构造函数，把另一个容器的 `[first, last)` 区间整段拷进来，重复的 key 自动折叠。词典要被查 O(n²) 次，留在 `vector` 里每次线性扫是 O(1000 × 20)，转成哈希集合后每次 O(词长)。

`unordered_set` 就是没有 value 的 `unordered_map`：`insert` 放入，`count(k)` 返回 0 或 1（类型是 `size_t`，所以写 `> 0` 比较），迭代顺序无意义。

```cpp
int n = (int)s.size();
vector<bool> ok(n + 1, false);
ok[0] = true;
```
`n + 1` 格，不是 `n` 格：下标是长度，长度可以取到 n。`ok[0] = true` 是全表的种子——它说的是"空前缀可以切成零个词"，没有任何转移能算出它。漏写的话整张表全 false，症状看起来像转移写错了。

```cpp
for (int i = 1; i <= n; ++i) {
    for (int j = 0; j < i; ++j) {
        if (ok[j] && dict.count(s.substr(j, i - j)) > 0) {
            ok[i] = true;
            break;
        }
    }
}
```
外层 i 是"前缀长度"，内层 j 是"最后一段的起点"。`s.substr(j, i - j)` 是从下标 j 起、长度 `i - j` 的那一段，也就是 `s[j..i-1]`——第二个参数是**长度**，和第 5 题一样。

两个条件缺一不可：`ok[j]` 保证前面那截本身能切开，`dict.count(...)` 保证最后这段是个完整的词。找到一个可行的 j 就 `break`，因为答案是布尔的，再找也不会更真。

顺序为什么合法：`ok[i]` 只读 `ok[0..i-1]`，全是更早填的格。这里没有第 5 题那种"必须按长度填"的纠结，因为一维表的自然顺序已经满足依赖。

```cpp
return ok[n];
```

## 复杂度

时间 O(n² · L)：n² 个 (i, j) 组合，每个要 `substr` 出一段并哈希，段长最多 L = 20（更长的段一定不在词典里，可以剪掉，见下）。n ≤ 300 时约 300² × 20 ≈ 1.8e6，稳。

空间 O(n + 词典总字符数)。

一个常见的剪枝：先算出词典里最长的词长 `maxLen`，内层循环只让 j 从 `max(0, i - maxLen)` 开始——超过 `maxLen` 的段不可能是词。本题数据量下不做也过，知道有这一手即可。

## 为什么贪心不行

「每次从当前位置切最长的能匹配的词」在 `s = "cars"`、词典 `{"car", "ca", "rs"}` 上就死了：先吃掉 `car`，剩下 `s` 无路可走，于是报 false，而正确切法是 `ca | rs`。任何"只做一次选择就不回头"的做法都会栽在这种地方。DP 的价值就在于它把**所有**切点都试了，而且靠表把重复的子问题只算一次。

## 和回溯的关系

递归写法是：`canBreak(start)` = 存在一个词是 `s` 从 start 开始的前缀，且 `canBreak(start + 词长)`。裸递归在 `"aaaa...ab"` 配 `{"a","aa","aaa",...}` 这种数据上会指数爆炸，因为 `canBreak(k)` 被反复重算。加一个 `vector<int> memo(n, -1)` 记住每个 start 的结果就变成"记忆化搜索"，复杂度和本文的填表法完全一样——**记忆化搜索和填表是同一个算法的两种写法**，一个从大问题往下递归，一个从小问题往上填表。这六道题都能用记忆化写，但填表更容易看清依赖关系，先练填表。

## exercise 答案要点

- ex1：`return unordered_set<string>(words.begin(), words.end());`；`return dict.count(s.substr(start, len)) > 0;`。
- ex2：`for (int j = 0; j < i; ++j) if (ok[j] && dict.count(s.substr(j, i - j)) > 0) return true; return false;`。i = 0 时循环一次不跑，直接返回 false——这正说明 `ok[0]` 必须手填。
- ex3：把 OR 换成加法，`ways[0] = 1`，`if (dict.count(...) > 0) ways[i] += ways[j];`，且**不能 break**（每个切点都贡献一种方案）。`"aaa"` 配 `{"a","aa"}` 的答案是 3，`"aaaa"` 是 5——斐波那契的形状，因为最后一段只能是 1 个或 2 个 a。
