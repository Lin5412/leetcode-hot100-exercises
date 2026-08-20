# 347. Top K Frequent Elements

- 难度 Medium | 分组 Heap | 第 12 天第 3 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/top-k-frequent-elements/

## 题意

返回数组里出现次数最多的 k 个元素，**返回顺序任意**（本地断言用的是 `EXPECT_SET_EQ`，会先排序再比，你不用管顺序）。题目保证答案唯一，也就是不会出现「第 k 名和第 k+1 名次数相同」这种平局。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_freq_to_pairs` | `unordered_map` 计数 → 倒成 `vector<pair<int,int>>` → `sort`。附带练 C++17 的结构化绑定 `for (auto& [val, c] : freq)` 和 pair 的默认比较（先比 `.first`，平局再比 `.second`） |
| `ex2_heap_of_pairs` | `priority_queue<pair<int,int>>`：pair 自带 `<`，所以堆能直接装 pair。也给出了 pair 版小顶堆那一长串模板参数 |
| `ex3_lambda_comparator` | 自定义比较器：`auto cmp = [](...){...};` + `priority_queue<T, vector<T>, decltype(cmp)> pq(cmp);`，以及「`cmp(a,b) == true` 表示 a 后出堆」这个反直觉的方向 |

本题 = ex1 的计数 + ex2 的 pair 堆（按 215 的方式限制成大小 k）。**ex3 在参考解里其实用不上** —— 因为把 pair 存成 `{次数, 值}` 就自动按次数排了。但自定义比较器是必须掌握的写法，后面绕不开，所以单独练一个。

## 操作步骤

1. 依次填 `exercises/` 下的 TODO，每个跑 `.\tools\run.ps1 347 ex1`（ex2、ex3 同理）。
2. 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 347 solution`。
3. 通过后把 `class Solution { ... };` 粘到 LeetCode 提交。

## 复杂度目标

设 n 是数组长度、m 是不同值的个数。计数 O(n)，然后维护一个大小为 k 的小顶堆 O(m log k)，总共 **O(n + m log k)**，满足题目 follow up 要求的「优于 O(n log n)」。

把所有 pair 排序后取前 k 个是 O(n + m log m)，能 AC，但正好踩在 follow up 想排除的那条路上。

## 易错点

- **pair 存成 `{次数, 值}` 而不是 `{值, 次数}`**。堆是按 `.first` 排的，你要按次数排。存反了会变成按值大小取前 k，全错。
- 取出答案时是 `pq.top().second`（值），不是 `.first`（次数）。
- 和 215 一样：要的是「次数最大的 k 个」，所以用**小顶堆**淘汰次数最小的那个。
- `(int)pq.size() > k`，别拿 `size_t` 直接和 `int` 比。
- 数组里有负数（`-10^4 <= nums[i]`），不能用 `nums[i]` 当数组下标来计数，老老实实用哈希表。

## 卡住了

别直接翻 `_reference/`。

