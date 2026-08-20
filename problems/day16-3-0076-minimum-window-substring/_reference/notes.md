# 76 参考解讲解

做完题再看。

## 整体思路

滑动窗口的「求最短」形态，加上一个 O(1) 的合法性判据。

- `need[128]`：t 里每个字符要求的份数。`required`：t 里不同字符的个数。
- `have[128]`：当前窗口里每个字符的份数。`formed`：已经凑够份数的字符**种类数**。
- 窗口合法 ⟺ `formed == required`。

外层 `right` 一路向右扩，每扩一格就尽量往右推 `left` 把窗口压到最短，压不动了（合法性一旦破掉）就停下来继续扩 `right`。每次压之前记一次当前长度，全程取最小。

## 逐段说明

```cpp
vector<int> need(128, 0);
int required = 0;
for (char c : t) {
    if (need[c] == 0) ++required;
    ++need[c];
}
```
`required` 数的是**不同字符数**，不是 `t.size()`。判断放在 `++need[c]` 之前：这一槽此刻还是 0，说明这个字符第一次见到。

```cpp
char entering = s[right];
++have[entering];
if (have[entering] == need[entering]) ++formed;
```
先加计数，再判等。等号成立的那一刻，正是这一种字符「刚刚凑够」的时刻，`formed` 加一。

用 `==` 而不是 `>=` 有两个作用。第一，每种字符只在跨过门槛时触发一次，t 要 2 个 `a` 而窗口有 3 个 `a` 时不会重复加。第二，不在 t 里的字符 `need` 是 0，而它一旦在窗口里 `have` 至少是 1，永远不相等，所以自动被排除，不需要额外写「c 是否在 t 里」的判断。

```cpp
while (formed == required) {
    if (right - left + 1 < bestLen) { bestLen = right - left + 1; bestStart = left; }
    char leaving = s[left];
    if (have[leaving] == need[leaving]) --formed;
    --have[leaving];
    ++left;
}
```
这是「求最短」模板和「求最长」模板的分水岭：收缩发生在窗口**合法**的时候，而且答案在收缩**之前**记录。含义是：只要窗口还合法，就说明左端还有冗余，继续挤；挤到不合法的前一刻，就是以当前 `right` 结尾的最短合法窗口。

出窗口的两行顺序和进窗口相反：先判等再减。此刻 `have` 正好等于 `need`，减完就要低于要求了，所以这一种字符即将失守，`formed` 减一。如果把判断放到 `--have` 之后，等号会在「已经少了一个」时才成立，`formed` 就晚了一拍。

严格小于号 `<` 保证并列时保留先遇到的那个（也就是最左的），符合题意。

```cpp
return (bestLen == INT_MAX) ? "" : s.substr(bestStart, bestLen);
```
只记两个 int，最后切一次。每轮都 `substr` 一次会白白多出 O(n) 的拷贝。`bestLen` 还停在 `INT_MAX` 就说明窗口一次都没合法过，返回空串。

## 复杂度

时间 O(m + n)：建 `need` 是 O(n)，`right` 和 `left` 各把 s 走一遍是 O(m)，每一步的工作是 O(1)。空间 O(1)：两张 128 槽的表加几个 int，与输入长度无关。

## 为什么两个指针都不回头是对的

固定 `right`，能覆盖 t 的窗口的左端点集合是一个前缀区间 `[0, L(right)]`——左端越靠左窗口越大，越可能覆盖。而 `right` 增大时窗口只会变大，`L(right)` 只增不减。所以 `left` 沿着 `L` 单调往右走就够了，永远不需要退回去重试。这条单调性正是滑动窗口能成立的前提；#3 里的对应说法是「不合法的窗口扩大之后还是不合法」。

## exercise 答案要点

- ex1：建 `need` 和 `have` 两张表，扫 128 槽数 `have[i] < need[i]` 的槽数。不用担心不在 t 里的字符，那些槽 `need` 是 0，`have` 不可能是负数。
- ex2：`for i` 枚举起点、`for len` 枚举长度，`covers(s.substr(i, len), t)` 为真时和当前最优比长度。并列取最左要用严格小于。
- ex3：两条更新规则，进的时候 `++have[c]` 在前、判等在后；出的时候判等在前、`--have[c]` 在后。两个循环都是 `for (char c : s)`。
- ex4：`while (windowSum >= target)` 里面先 `best = min(best, right - left + 1)` 再踢左端；最后 `return (best == INT_MAX) ? 0 : best;`。
