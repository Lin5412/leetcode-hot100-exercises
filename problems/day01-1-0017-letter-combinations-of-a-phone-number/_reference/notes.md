# 17 参考解讲解

做完题再看。

## 整体思路

digits 的每一位决定答案的一位，第 i 位可选的字符集合就是 `letters[digits[i] - '2']`。于是问题是「每层从一个给定字符集里选一个」的标准回溯，深度等于 `digits.size()`。

## 逐段说明

```cpp
if (digits.empty()) return {};
```
唯一的特判。不写的话，`dfs(0)` 立刻满足 `depth == digits.size()`，会把空串 `""` 当成一个合法答案推进结果，返回 `[""]`。

```cpp
static const string letters[8] = {"abc", "def", ..., "wxyz"};
```
键盘只有 2-9 八个键，用定长数组比 `unordered_map` 更直接。`static` 保证这张表只构造一次；`digits[depth] - '2'` 把字符转成 0..7 的下标，这是 C++ 里字符转下标的标准写法（`'5' - '2' == 3`）。

```cpp
function<void(size_t)> dfs = [&](size_t depth) { ... };
```
C++ 的 lambda 没有名字，无法直接递归调用自己，所以要先声明一个有名字的 `std::function` 变量，`[&]` 按引用捕获外层的 `res` / `cur` / `digits`，让所有递归层共享同一份对象。代价是 `std::function` 有一点运行时开销，本题规模下无所谓。

```cpp
cur.push_back(c);
dfs(depth + 1);
cur.pop_back();
```
choose / explore / un-choose。`res.push_back(cur)` 存的是 `cur` 的副本，所以之后的 `pop_back` 不会影响已经存进去的答案 —— 这就是整个搜索只需要一个 `cur` 对象的原因。

## 复杂度

时间 O(4^n · n)，n = digits.size()，4 是单个键最多的字母数，乘 n 是把每个答案字符串拷进结果的开销。额外空间 O(n)（递归栈 + `cur`），不计返回值。

## exercise 答案要点

- ex1：一个 `string cur` 边加边 `res.push_back(cur)`；`dropLast` 循环里必须先判 `!s.empty()` 再 `pop_back`，对空串 `pop_back` 是未定义行为。
- ex2：`letters[digit - '2']`，或者 `static const unordered_map<char,string> table = {{'2',"abc"},...}; return table.at(digit);`
- ex3：和上面的骨架完全一样，只是把 `letters[...]` 换成 `groups[depth]`，并且要对 `groups` 为空特判。
