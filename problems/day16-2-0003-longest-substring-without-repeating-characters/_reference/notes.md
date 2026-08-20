# 3 参考解讲解

做完题再看。

## 整体思路

滑动窗口的标准「求最长」形态。窗口 `[left, right]` 始终维持「内部无重复字符」这条不变量，用一张 128 槽的计数表 `freq` 当窗口的摘要。

每轮把 `s[right]` 放进窗口，如果它的计数变成了 2，说明窗口里出现了重复；而重复的只可能是它自己（窗口上一刻是干净的），所以只要从左边一直踢到 `freq[s[right]]` 回落到 1 就修好了。修好之后窗口一定合法，用它的长度更新答案。

## 逐段说明

```cpp
vector<int> freq(128, 0);
```
`vector<T> v(count, value)` 这个两参数构造你在 #51 的 `vector<string> b(n, string(n, '.'))` 里见过。128 个 int 覆盖全部 ASCII 码；题目说字符是字母、数字、符号和空格，都在 0..127 内。用 `unordered_map<char,int>` 也对，但慢且啰嗦。

```cpp
++freq[s[right]];
```
`s[right]` 是一个 `char`，拿它当下标时用的就是它的 ASCII 码值（`'A'` 是 65，`'a'` 是 97）。这和 #17 的 `letters[digit - '2']` 是同一个惯用法，只是这里不需要偏移。

```cpp
while (freq[s[right]] > 1) {
    --freq[s[left]];
    ++left;
}
```
判据只看刚进来的那个字符。窗口在这一轮之前是无重复的，所以唯一可能超过 1 的槽就是 `s[right]` 这一槽。

两行的顺序不能反：先把 `s[left]` 从摘要里减掉，再把 `left` 挪走。反过来会漏掉一个字符的计数，摘要立刻失真。

这个 while 看着像嵌套循环，但 `left` 在整个函数里单调递增、总共最多走 n 步，所以两层加起来仍是 O(n)。判断一段代码是不是 O(n²)，看的是指针会不会回退，不是看有没有嵌套。

```cpp
best = max(best, right - left + 1);
```
闭区间，长度是 `right - left + 1`。放在 while 之后，此刻窗口保证合法。

## 复杂度

时间 O(n)：`right` 走 n 步，`left` 至多走 n 步。空间 O(1)：128 个 int 是常数，与输入长度无关。

## 另一种常见写法（了解即可）

有人用 `lastSeen[c]` 记每个字符最后一次出现的下标，遇到重复时直接把 `left` 跳到 `lastSeen[c] + 1`：

```cpp
if (lastSeen[s[right]] >= left) left = lastSeen[s[right]] + 1;
lastSeen[s[right]] = right;
```

它少了内层 while，看起来更"聪明"，但 `>= left` 这个条件极容易漏（漏了就会让 `left` 回退，答案偏大，`"abba"` 这个用例专治这种写法）。计数表 + while 的版本更笨也更稳，两者都是 O(n)。

## exercise 答案要点

- ex1：`vector<int> freq(128, 0); for (char c : s) ++freq[c];` 之后扫 128 个槽，数 `> 0` 的槽个数（不同字符数）或找 `> 1` 的槽（有重复）。
- ex2：`windowSum += nums[right];` → `while (windowSum > limit) { windowSum -= nums[left]; ++left; }` → `best = max(best, right - left + 1);`。注意当单个元素就超过 limit 时，while 会把 `left` 推到 `right + 1`，长度算出来是 0，正好是「空段」这个合法答案，不会出负数。
