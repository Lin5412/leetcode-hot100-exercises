# 238. Product of Array Except Self

- 难度 Medium | 分组 Misc | 第 20 天第 4 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/product-of-array-except-self/

## 题意

返回数组 `answer`，其中 `answer[i]` 等于 `nums` 里**除 `nums[i]` 之外**所有元素的乘积。

硬性要求两条：**O(n) 时间**，**不许用除法**。（保证任何前缀积、后缀积都在 32 位内，所以 `int` 够用。）

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_prefix_products` | 前缀积：`pre[i]` = i 左边所有元素的乘积，一趟从左往右，一个 running 变量 |
| `ex2_suffix_products` | 后缀积：`suf[i]` = i 右边所有元素的乘积，一趟从右往左。顺带练倒序 for 循环为什么必须用 `int` 而不是 `size_t` |

本题 = `answer[i] = pre[i] * suf[i]`。两个 exercise 各给你一半，逐位相乘即可。

## 关键点：为什么不能用除法

「全体乘积除以 `nums[i]`」看似 O(n) 一行解决，但 `nums[i]` 可能是 0，除法直接崩；就算特判 0 的个数，题目也明说了禁止除法。前缀积 × 后缀积则天然处理 0：只有一个 0 时，只有 0 那一位的答案非零；有两个及以上 0 时，所有位都是 0。你什么都不用特判。

## 操作步骤

1. 填 `exercises/` 里的 TODO，每写完一个跑一次：`.\tools\run.ps1 238 ex1`（换成 ex2）。
2. 两个 exercise 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 238 solution`。
3. 本地通过后把 `class Solution { ... };` 整块粘到 LeetCode 提交。

## 复杂度目标

时间 O(n)，两趟扫描。空间：开 `pre` 和 `suf` 两个数组是 O(n) 额外空间，能 Accepted；follow-up 要求 O(1) 额外空间（返回值不算），做法是**先把前缀积直接写进答案数组，第二趟只用一个标量变量携带后缀积，边走边乘进去**。参考解取的是后者，notes 里有推导。

绝对不要写两层循环（对每个 i 重新乘一遍其余元素）——那是 O(n²)，n = 10^5 时 TLE。

## 易错点

- 倒序循环的下标必须声明成 `int`。写成 `for (size_t i = n - 1; i >= 0; --i)` 会死循环：无符号数永远 `>= 0`，减到 0 再减就绕回一个巨大的数，紧接着越界。
- 循环体内两句话的顺序：先把 running 值存进 `out[i]`，**再**把 `nums[i]` 乘进 running。反过来的话 `out[i]` 里就含了 `nums[i]` 自己。
- `out[0]` 的前缀积是 1，`out[n-1]` 的后缀积是 1——「空乘积等于 1」。初始化成 0 的话整个答案全是 0。
- LeetCode 签名是 `vector<int>& nums`，非 const 引用，本地 `main` 里必须传具名变量。

## 卡住了

别直接翻 `_reference/`。

