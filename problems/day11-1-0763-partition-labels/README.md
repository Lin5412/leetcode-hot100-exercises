# 763. Partition Labels

- 难度 Medium | 分组 Greedy | 第 11 天第 1 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/partition-labels/

## 题意

给一个只含小写字母的字符串 `s`，把它切成尽可能多的段，要求**同一个字母只能出现在一段里**。按顺序返回每段的长度。

例：`"ababcbacadefegdehijhklij"` → `[9,7,8]`，对应 `"ababcbaca"` / `"defegde"` / `"hijhklij"`。

## 关键量：每个字母最后出现的位置

某段一旦包含了字母 `c`，就必须一直延伸到 `c` 最后一次出现的位置。所以：

1. 先扫一遍，记下每个字母**最后出现的下标** `lastPos[c]`（26 个槽位的数组就够）。
2. 再扫一遍，维护 `segEnd` = 当前段里所有字母的 `lastPos` 的最大值。走到 `i == segEnd` 时，说明这一段里的字母都已经收完，**这里就是最靠左的合法切点**，切，记下长度 `i - segStart + 1`，下一段从 `i + 1` 开始。

「最靠左就切」保证了段数最多——这就是贪心。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_last_index_table` | 26 槽位表：`vector<int> pos(26, -1);` 与 `pos[s[i] - 'a'] = i;`，后写覆盖先写所以一遍扫描就得到「最后一次」 |
| `ex2_cut_by_running_end` | 切割的走法本身：`segEnd = max(segEnd, reach[i]);`，`i == segEnd` 时切。ex2 把字母抽掉了，直接给你每个位置的 reach 值 |

本题 = ex1 造表 + ex2 的走法，中间那一步是「位置 i 的 reach 就是 `lastPos[s[i] - 'a']`」。

## 操作步骤

1. 依次填 `exercises/` 下的 TODO，每个跑 `.\tools\run.ps1 763 ex1`（ex2 同理）。
2. 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 763 solution`。
3. 通过后把 `class Solution { ... };` 粘到 LeetCode 提交。

## 复杂度目标

时间 O(n)（两遍扫描），额外空间 O(26) = O(1)。

## 易错点

- 表要**先整个建完**再开始第二遍扫描。边扫边建表是错的：切点判断需要用到右边还没扫到的信息。
- 段长是闭区间长度 `i - segStart + 1`，别漏 `+ 1`。
- 局部变量别起名 `end` / `begin`：`std::end` / `std::begin` 存在，遮蔽它们会让报错变得很难读。参考解用 `segStart` / `segEnd`。
- `s[i] - 'a'` 得到 0..25 的下标。这是本题里字符转下标的唯一手段，`unordered_map<char,int>` 也能做但没必要。

## 卡住了

别直接翻 `_reference/`。

