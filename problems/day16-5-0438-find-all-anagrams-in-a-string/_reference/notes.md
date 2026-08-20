# 438 参考解讲解

做完题再看。

## 整体思路

异位词判定 = 字母计数表相同。给 `p` 算一张固定的表 `need`，再让长度为 `m = p.size()` 的定长窗口在 `s` 上滑，用 `have` 维护窗口内的计数。窗口每右移一格只改两个字母，所以维护是 O(1)，比较是 O(26)。

## 逐段说明

```cpp
int n = (int)s.size();
int m = (int)p.size();
if (m > n) return res;
```
一开始就把长度转成 `int`。后面要算 `i - m`，如果留在 `size_t` 上，`i < m` 时这个减法会回绕成一个天文数字，然后拿去做下标，直接越界。`m > n` 的守卫同理：没有任何窗口，直接返回空。

```cpp
vector<int> need(26, 0);
vector<int> have(26, 0);
for (char c : p) need[c - 'a'] += 1;
```
`vector<int> v(26, 0)` 是「26 个元素、都初始化成 0」，注意这是圆括号，写成 `vector<int> v{26, 0}` 会得到一个含两个元素 26 和 0 的 vector——花括号在 vector 上是初始化列表，含义完全不同。

`c - 'a'` 把 `'a'..'z'` 映射到 `0..25`，和 day 1 的 `digits[i] - '2'` 是同一个套路。

```cpp
have[s[i] - 'a'] += 1;
if (i >= m) have[s[i - m] - 'a'] -= 1;
if (i >= m - 1 && have == need) res.push_back(i - m + 1);
```
三行就是整个算法。第一行：`i` 进入窗口。第二行：窗口已经超长了，把 `i - m` 这个字母吐出去（`i == m` 时窗口才第一次超长，所以条件是 `>= m`）。第三行：`i >= m - 1` 表示窗口已满，此时窗口是 `[i-m+1, i]`，起点就是 `i - m + 1`。

`have == need` 是 `std::vector` 的 `operator==`，逐元素比较，长度相同且每个元素相等才为真。

## 复杂度

时间 O(26n)。有人会为了去掉那个 26 而维护一个 "有多少个字母的计数已经匹配上了" 的计数器，把每步降到 O(1)，总时间 O(n)。写法更容易出错，收益在 n = 3e4 时看不出来，不建议一上来就写。

空间 O(1)：两张表都是固定 26 个 int，与输入规模无关。

## exercise 答案要点

- ex1：`vector<int> cnt(26, 0); for (char c : s) cnt[c - 'a'] += 1;`；`isAnagram` 一行 `return countLetters(a) == countLetters(b);`。
- ex2：`total += nums[i];` 之后 `if (i >= k) total -= nums[i - k];`，再 `if (i >= k - 1) res.push_back(total);`。`k > n` 要先挡掉。这三行的下标条件和 solution 里的完全一致，只是把 `total` 换成了 26 长度的表。
