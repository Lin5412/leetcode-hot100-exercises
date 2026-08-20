# 76. Minimum Window Substring

- 难度 **Hard** | 分组 Sliding Window | 第 16 天第 3 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/minimum-window-substring/

## 题意

给两个字符串 s 和 t，返回 s 中**最短的、包含 t 全部字符（含重复次数）的连续子串**。没有就返回 `""`。题目保证答案唯一。

```
s = "ADOBECODEBANC", t = "ABC"  ->  "BANC"
s = "a",  t = "a"               ->  "a"
s = "a",  t = "aa"              ->  ""      （s 里只有一个 a，不够）
```

注意 t 里的重复是要算数的：t = `"aab"` 要求窗口里至少两个 `a` 和一个 `b`。

## 这是 Sliding Window 组最难的一题，难在状态而不在走法

走法和 #3 是同一套滑动窗口，先做完 #3 再来。本题真正难的是「窗口是否合法」这个判断要维护**两层状态**：

1. **窗口里每个字符各有几个** —— 一张 128 槽的计数表 `have`，配一张从 t 建出来的 `need`。
2. **已经凑够的字符种类数** —— 一个整数 `formed`。窗口合法 ⟺ `formed == required`（`required` 是 t 里不同字符的个数）。

为什么要第二层？因为只有第一层的话，每次判断合法都得扫 128 个槽，O(128·n)，而且完全浪费了「窗口每次只变一个字符」这个事实。`formed` 让判断变成 O(1) 的一次整数比较。

维护 `formed` 的两条规则短，但不对称，这是本题的核心考点：

```cpp
// 字符 c 进入窗口
++have[c];
if (have[c] == need[c]) ++formed;      // 先加，后判：刚刚够上

// 字符 c 离开窗口
if (have[c] == need[c]) --formed;      // 先判，后减：正好够、马上要不够
--have[c];
```

判断的位置一进一出正好相反。写反了 `formed` 就会漂，而且漂得很隐蔽。用 `==` 而不是 `>=` 也是有意的：等号在「刚好跨过门槛」的那一刻只触发一次，t 要两个 `a` 而窗口有三个 `a` 时不会重复计数；同时不在 t 里的字符 `need` 是 0、`have` 至少是 1，永远不相等，也就自动被排除了，不需要额外判断「c 在不在 t 里」。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_missing_kinds` | 「覆盖」到底是什么意思：两张计数表逐槽比较，返回还差几种字符 |
| `ex2_brute_min_window` | 用暴力枚举把答案的定义写出来（最短、并列取最左、没有就 `""`），顺便练 `s.substr(pos, len)` 和「保留最优解」的记账。O(n³)，会 TLE，但它是你的对照组 |
| `ex3_formed_trace` | 上面那两条更新规则。让你分别模拟「一个个进」和「一个个出」，把 `formed` 的轨迹打出来 |
| `ex4_shrink_template` | 「求最短」版的窗口模板。和 #3 的「求最长」版是镜像关系，收缩时机和记录时机全反过来 |

本题 = ex4 的模板 + ex3 的 `formed` 当合法性判据 + ex2 的输出记账。

## 求最长 vs 求最短：两个模板要分清

| | #3 求最长 | 本题求最短 |
|---|---|---|
| 内层 while 的条件 | 窗口**不合法**时收缩（修复） | 窗口**合法**时收缩（压榨） |
| 更新答案的位置 | while **之后** | while **里面**，每次收缩前 |
| 答案初值 | `0`，往大了长 | `INT_MAX`，往小了缩 |
| 最后 | 直接返回 | 要把 `INT_MAX` 翻译回 `""` |

## 操作步骤

1. 按顺序打开 `exercises/` 里的文件，只填 `// TODO` 下面那段。文件顶部的 TIPS 就是你需要的全部语法。
2. 每写完一个就跑：`.\tools\run.ps1 76 ex1`（换成 ex2、ex3、ex4）。绿了再进下一个。
3. 四个 exercise 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 76 solution`。
4. 本地通过后，把 `class Solution { ... };` 整块（不要带下面的 `main`）粘到 LeetCode 提交。

## 复杂度目标

时间 **O(m + n)**（m、n 分别是 s 和 t 的长度），`left` 和 `right` 各扫一遍 s。空间 O(1)，两张 128 槽的表是常数。

s 长度上限 100000，ex2 的 O(n³) 暴力必然 TLE，只能用来在小数据上对拍。

## 易错点

- **记录的是子串而不是下标**。每次收缩都 `substr` 一次，复杂度会退化。只记 `bestStart` 和 `bestLen` 两个 int，最后才切一次 `s.substr(bestStart, bestLen)`。
- **`formed` 的加减判断放错了位置**。进的时候先加计数再判等，出的时候先判等再减计数。
- **用 `>=` 代替 `==`**：`have[c] >= need[c]` 会在每次新增时都触发，`formed` 直接爆掉。
- **忘了 `required` 是「不同字符数」而不是 `t.size()`**。t = `"aab"` 的 `required` 是 2，不是 3。
- **没答案时返回错东西**。`bestLen` 停在 `INT_MAX` 就说明一次都没合法过，返回 `""`。`INT_MAX` 在 `<climits>` 里，`bits/stdc++.h` 已经包含了。
- 别给局部变量起名 `count` / `max` / `min` / `size` / `data` / `find`。

## 卡住了

这是 Hard，卡住是正常的，可以撑到二十分钟。别直接翻 `_reference/`。

