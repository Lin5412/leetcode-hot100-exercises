# 3. Longest Substring Without Repeating Characters

- 难度 Medium | 分组 **Sliding Window**（你的第一道滑动窗口） | 第 16 天第 2 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/longest-substring-without-repeating-characters/

## 题意

给字符串 s（长度 ≤ 100000，可含字母、数字、符号、空格），返回**不含重复字符的最长子串的长度**。子串必须连续。

```
"abcabcbb" -> 3    ("abc")
"bbbbb"    -> 1    ("b")
"pwwkew"   -> 3    ("wke"，不是 "pwke"，那是子序列不是子串)
```

## 这是你的第一道滑动窗口，先读这一段

滑动窗口解决的是一类固定的问题：**在一个数组或字符串里找满足某条件的最优连续区间**。暴力枚举所有区间是 O(n²) 个区间乘上每个的检查代价。窗口法把它压到 O(n)，靠的是条件本身的一个性质：

> 一个区间不合法时，把它继续往右扩只会更不合法。

（本题里：一段里已经有重复字符了，再往右接一个字符也不可能把重复消掉。）

有了这条性质，就不需要每次从头枚举左端点。维护一个区间 `[left, right]`，两个指针**只往右走、绝不回头**：

```
for right = 0 .. n-1:
    把 right 位置的元素放进窗口          （扩张）
    while 窗口不合法:
        把 left 位置的元素踢出窗口       （修复）
        ++left
    此刻窗口合法，用它的长度更新答案
```

`left` 和 `right` 各自最多走 n 步，所以尽管里面套着 while，整体仍是 O(n)。这就是模板的全部。

三个容易写坏的细节：
1. 窗口是闭区间 `[left, right]`，长度是 `right - left + 1`。这里差一就全盘差一。
2. 「放进」和「踢出」必须是严格互逆的一对操作，否则你维护的那份窗口摘要会失真。
3. 更新答案要放在 while **之后**，那时窗口才是合法的。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_char_count_array` | 用 `vector<int> freq(128, 0)` 当字符计数表，`++freq[c]`——字符当下标就是它的 ASCII 码。这是本题和 #76 共用的窗口摘要 |
| `ex2_window_template` | 模板本身。故意换成一道数组题（最长的和不超过 limit 的连续段），让你记住的是形状而不是某一题的细节 |

本题 = ex2 的模板 + ex1 的计数表当摘要。合法性判据：刚进来的那个字符 `s[right]` 的计数不能超过 1——别的字符不可能突然变成重复的，因为窗口上一刻还是干净的。

## 操作步骤

1. 按顺序打开 `exercises/` 里的文件，只填 `// TODO` 下面那段。文件顶部的 TIPS 就是你需要的全部语法。
2. 每写完一个就跑：`.\tools\run.ps1 3 ex1`（换成 ex2）。绿了再进下一个。
3. 两个 exercise 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 3 solution`。
4. 本地通过后，把 `class Solution { ... };` 整块（不要带下面的 `main`）粘到 LeetCode 提交。

## 复杂度目标

时间 O(n)，`left` 和 `right` 各扫一遍。空间 O(1)——128 个计数槽是常数，和 n 无关。

## 易错点

- **长度算成 `right - left`**。闭区间，要 `+ 1`。
- **收缩时忘了同步减计数**：`++left` 之前必须 `--freq[s[left]]`，两个动作是一对。只动指针不动摘要，后面的判断全是错的。
- **在 while 里面更新答案**。那时窗口可能还不合法（本题是「还有重复」）。答案要在 while 出来之后更新。
- **忘了给局部变量写类型**。`left = 0;` 少一个 `int` 就是编译错误；更糟的是变量名撞上 `std::count` 之类的名字时报错完全看不出根因。本题的变量一律叫 `left` / `right` / `best` / `freq`，别用 `count` / `max` / `min` / `size` / `data` / `find`。
- 空串要返回 0。本题的模板天然满足（循环一次都不进），不需要特判。
- `(int)s.size()`：`size()` 无符号，直接和 `int` 的 `right` 比较会告警。

## 卡住了

先自己撑十分钟。别直接翻 `_reference/`。

