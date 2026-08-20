# 31. Next Permutation

- 难度 Medium | 分组 Misc | 第 19 天第 1 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/next-permutation/

## 题意

把 `nums` 变成它的**下一个字典序排列**：把这个数组的所有排列按字典序排成一列，返回紧挨着它后面的那个。如果它已经是最大的排列（比如 `[3,2,1]`），就变回最小的那个（升序 `[1,2,3]`）。

必须**原地修改**，只用常数额外空间，函数返回 `void`。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_find_pivot` | 从右往左找最后一个「上升位」`v[i] < v[i+1]`，找不到返回 -1。顺带练 `size()` 是无符号类型这个坑 |
| `ex2_find_successor` | 在后缀里从右往左找第一个**严格大于** `v[pivot]` 的元素 |
| `ex3_swap_and_reverse` | 两步物理操作：`swap(v[i], v[j])` 和 `reverse(v.begin() + from, v.end())` |

本题 = ex1 找 pivot → ex2 找替换者 → 交换 → ex3 反转 pivot 之后的整段。pivot 为 -1 时跳过前两步，直接从下标 0 反转，正好得到升序。

## 为什么是这三步

字典序要「变大，但尽可能少变大」，所以改动位置要尽量靠右。从右往左看，一段不上升的后缀（如 `5 4 4 2`）已经是这几个数能排出的最大排列，动它内部只会变小，所以必须往左退到第一个上升位 `i`。把 `v[i]` 换成后缀里比它大的最小值，整体就刚好变大了一点点；换完后缀依然不上升，也就是仍然是最大排列，而我们要的是最小的，所以整段反转。全程 O(n)，不需要排序。

## 操作步骤

1. 按顺序打开 `exercises/` 里的文件，只填 `// TODO` 下面那段。文件顶部的 TIPS 就是你需要的全部语法。
2. 每写完一个就跑：`.\tools\run.ps1 31 ex1`（换成 ex2、ex3）。绿了再进下一个。
3. 三个 exercise 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 31 solution`。
4. 本地通过后，把 `class Solution { ... };` 整块（不要带下面的 `main`）粘到 LeetCode 提交。

## 复杂度目标

时间 O(n)，额外空间 O(1)。用 `sort` 排后缀也能过（O(n log n)），但反转就够，不要多花这一下。

## 易错点

- **返回 `void`，不要 `return nums;`**。`solution.cpp` 的每条断言都先重新构造一个新的 `vector`，因为上一次调用已经把旧的那个改掉了。你自己加测试时也必须这样。
- `for (size_t i = v.size() - 2; i >= 0; --i)` 是死循环：`size_t` 是无符号的，`i >= 0` 永远成立，而且长度为 1 时 `v.size() - 2` 不是 -1 而是一个巨大的正数。凡是循环变量需要能取到 -1，先 `(int)v.size()`。
- 找替换者要**严格大于**：后缀里等于 `v[pivot]` 的元素不算，否则换了等于没换。
- pivot 为 -1 的情况不要写成特判「排序整个数组」。`reverse(nums.begin() + pivot + 1, nums.end())` 里 `pivot + 1` 正好是 0，一行覆盖两种情况。

## 卡住了

先自己撑十分钟。别直接翻 `_reference/`。

