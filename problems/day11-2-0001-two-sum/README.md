# 1. Two Sum

- 难度 Easy | 分组 Hashing | 第 11 天第 2 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/two-sum/

## 从这题开始换主题

Greedy 组到 #763 为止，从这题起是 Hashing 组。哈希表的原理（冲突、装载因子、平均 O(1)）你在 CS225 学过，**要补的全是 STL 的机械写法**：`unordered_map` 怎么插、怎么查、怎么遍历，`count` 和 `find` 的区别，以及 `operator[]` 会静默插入这个必踩的坑。三个 exercise 就是奔着这些去的，题本身反而很短。

## 题意

给数组 `nums` 和目标值 `target`，返回**两个下标**（不是两个值），使这两个位置的数相加等于 `target`。保证恰有一组解，同一个元素不能用两次，返回顺序任意。

## 思路

暴力是 O(n²)。把它降到 O(n) 的办法是：扫到 `nums[i]` 时，它需要的搭档是 `need = target - nums[i]`，去问一个哈希表「`need` 之前出现过吗、在哪个下标」。

顺序至关重要：**先查，再把当前元素插进表**。反过来的话，`nums[i]` 会先把自己放进表里，然后在 `target == 2 * nums[i]` 时查到自己，一个元素被用了两次。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_map_lookup` | `unordered_map` 的建立与查询：`m[k] = v`、`m.count(k)`、`m.at(k)`、`m.find(k)`。第二个任务专门让你看到 `m[q]` 在 key 不存在时会把 map 撑大一格 |
| `ex2_map_frequency` | 计数惯用法 `++freq[x]`（这里静默插入正是你要的），以及遍历 map：`for (auto& kv : m)` 与 `kv.first` / `kv.second` |
| `ex3_seen_before` | 「先查后插」的顺序本身，用「第一个重复元素的下标」这个更简单的问题隔离出来 |

本题 = ex3 的骨架，把「查当前元素本身」换成「查 `target - nums[i]`」，并返回两个下标。

## 操作步骤

1. 依次填 `exercises/` 下的 TODO，每个跑 `.\tools\run.ps1 1 ex1`（ex2、ex3 同理）。
2. 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 1 solution`。
3. 通过后把 `class Solution { ... };` 粘到 LeetCode 提交。

## 复杂度目标

时间 O(n)，额外空间 O(n)。n 最大 10^4，O(n²) 也能过，但这题存在的意义就是那个哈希表。

## 易错点

- **返回下标不是返回值**。`return {i, j};` 里的花括号会直接构造出 `vector<int>`。
- **先查后插**。位置写反的话 `nums = [3, 3], target = 6` 之外的用例也可能出错。
- 想知道「key 在不在」时用 `count` 或 `find`，**不要用 `[]`**：`m[k]` 查不到就会插入一个默认值（`int` 是 0），map 会变大，判断也会失真。
- `m.at(k)` 在 key 不存在时抛异常；`const` 的 map 上只能用 `at()`，`[]` 根本不能编译。
- 值可能是负数、可能有重复，别自作聪明先排序——排完就丢了原始下标。

## 卡住了

别直接翻 `_reference/`。

