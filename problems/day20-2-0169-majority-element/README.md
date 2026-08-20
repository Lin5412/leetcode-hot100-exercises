# 169. Majority Element

- 难度 Easy | 分组 Misc | 第 20 天第 2 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/majority-element/

## 题意

给一个长度为 n 的数组 `nums`，返回其中的**多数元素**——出现次数**严格大于** `⌊n / 2⌋` 的那个值。题目保证它一定存在。

follow-up：能不能做到 O(n) 时间、O(1) 额外空间？本题的重点就是这个 follow-up。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_count_with_map` | 最朴素的解法：`unordered_map` 计数再取最大。正确但用了 O(n) 额外空间 |
| `ex2_boyer_moore_vote` | Boyer-Moore 摩尔投票：一个候选 + 一个计数器，一趟扫描，O(1) 空间。本题真正要记住的东西 |
| `ex3_verify_candidate` | 第二趟验证：数一数候选到底出没出现超过 `n / 2` 次。本题因为有保证可以省掉，但它是完整算法的一半 |

做完 ex2，本题就写完了：`solution.cpp` 里就是 ex2 的那个循环。

## 关键机制：候选 + 计数器

摩尔投票反直觉的地方在于，那个计数器**不是**「候选出现了多少次」，而是「候选还剩多少张没被抵消的票」：

- 计数器为 0 时，当前元素直接坐上候选的位子，计数器置 1；
- 之后遇到相同的元素就 `++`，遇到不同的就 `--`。

把 `--` 读成「一张候选的票和一张对手的票同归于尽」。多数元素占了一半以上，剩下所有元素加起来都不够跟它一一配对，所以无论怎么抵消，最后坐在位子上的只能是它。ex2 的注释里有更完整的说法，notes 里有严格一点的论证。

## 操作步骤

1. 按顺序填 `exercises/` 里的 TODO，每写完一个跑一次：`.\tools\run.ps1 169 ex1`（换成 ex2、ex3）。
2. 三个 exercise 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 169 solution`。
3. 本地通过后把 `class Solution { ... };` 整块（不要带下面的 `main`）粘到 LeetCode 提交。

## 复杂度目标

时间 O(n)，额外空间 O(1)。ex1 的哈希表写法是 O(n) 时间 + O(n) 空间，能过但没打到 follow-up。排序后取中位数是 O(n log n)，更差。

## 易错点

- `> n / 2` 是**严格大于**，且整数除法自动向下取整。n = 4 时需要出现 3 次以上才算，出现 2 次不算。
- 计数器要在**元素不同**时减、在计数为 0 时换人；两个分支写反会得到一个看着能跑但全错的版本。
- 局部变量不要起名 `count`。`using namespace std;` 会把 `std::count` 拉进来，`count = 0;` 的报错信息会变成「overloaded function」，跟真实原因毫无关系。
- LeetCode 的签名是 `int majorityElement(vector<int>& nums)`，参数是**非 const 引用**，本地 `main` 里必须传具名变量，临时量绑不上去。

## 卡住了

先自己撑十分钟。别直接翻 `_reference/`。

