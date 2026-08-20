# 49. Group Anagrams

- 难度 Medium | 分组 Hashing | 第 11 天第 3 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/group-anagrams/

## 题意

给一组字符串，把互为字母异位词（anagram，字母多重集合相同、顺序不同）的分到同一组，返回所有组。组间顺序、组内顺序都任意。

例：`["eat","tea","tan","ate","nat","bat"]` → `[["bat"],["nat","tan"],["ate","eat","tea"]]`。

## 思路：给每个字符串算一个「规范形式」当 key

判断两个串是不是异位词，最省事的办法是把两个串各自的字母排序后比较——`"eat"` 和 `"tea"` 都变成 `"aet"`。这个排序后的串就是**规范形式**：同一族的所有成员算出同一个 key，不同族算出不同 key。

于是分组就是一次哈希：`unordered_map<string, vector<string>>`，`groups[key].push_back(s)`。最后把 map 里所有的 value 收集成 `vector<vector<string>>` 返回。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_sorted_key` | `string t = s; sort(t.begin(), t.end());` —— 排序一个副本；`sort` 原地改、返回 `void` |
| `ex2_group_by_key` | `unordered_map<string, vector<string>>` 的分桶：`groups[key].push_back(item)` 一行搞定「没这个 key 就先建一个空 vector」；以及遍历 map 把桶收集出来 |

本题 = ex1 算 key + ex2 分桶，中间不需要任何额外逻辑。

## 操作步骤

1. 依次填 `exercises/` 下的 TODO，每个跑 `.\tools\run.ps1 49 ex1`（ex2 同理）。
2. 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 49 solution`。
3. 通过后把 `class Solution { ... };` 粘到 LeetCode 提交。

## 复杂度目标

设 n 为字符串个数、k 为最长字符串长度。时间 O(n · k log k)（每个串排一次序），空间 O(n · k)。

进阶（不必现在做）：key 也可以用「26 个字母的出现次数拼成的字符串」，那样单个 key 是 O(k + 26)，整体降到 O(n · k)。本题 k ≤ 100，排序写法完全够。

## 易错点

- **要排序的是副本**。`sort(s.begin(), s.end())` 直接排原串的话，最后存进结果的就是被打乱的串，答案全错。
- `sort` 返回 `void`，`string t = sort(...)` 不能编译。它是原地操作。
- 收集阶段 `for (auto& kv : groups) out.push_back(kv.second);`，`kv.second` 就是那个 `vector<string>`。用 `auto&` 而不是 `auto` 可以少一次整组拷贝。
- 输入可能含空串 `""`（它的 key 就是 `""`），结果是 `[[""]]`，不是 `[]`。
- `unordered_map` 的遍历顺序是任意的，所以你返回的组间顺序每次可能不同——这是允许的，本地断言用的是「忽略顺序」的比较。

## 卡住了

别直接翻 `_reference/`。

