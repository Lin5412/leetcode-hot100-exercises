# 189. Rotate Array

- 难度 Medium | 分组 Misc | 第 20 天第 3 题
- 英文原题全文：[statement_en.md](statement_en.md)
- 链接：https://leetcode.com/problems/rotate-array/

## 题意

把数组 `nums` 整体**向右**轮转 k 步：原来在下标 i 的元素跑到下标 `(i + k) % n`。k 非负，且可能远大于 n。

注意函数签名是 `void rotate(vector<int>& nums, int k)`——**没有返回值**，答案就是函数结束时 `nums` 自己的样子。这是一道原地修改型的题。

## 关键点与对应 exercise

| exercise | 练的关键点 |
|---|---|
| `ex1_reverse_whole` | 手写原地反转：两个下标对撞 + `swap`。顺带练「参数必须写成 `vector<int>&`」 |
| `ex2_reverse_range` | 同一个循环，但只反转 `[l, r]` 这一段。这是后面三次反转共用的零件 |
| `ex3_rotation_arithmetic` | 两条算术：`k %= n`（只有 k 模 n 有意义），`(i + k) % n`（落点下标） |
| `ex4_rotate_with_copy` | 开一个新数组按落点填好再拷回去。这是完全合法的一种答案，也是你验算三次反转的参照物 |

## 关键做法：三次反转

要在 O(1) 额外空间内完成，用这个恒等式：

```
原数组      [1 2 3 4 5 6 7]   k = 3
整体反转    [7 6 5 4 3 2 1]
反转前 k 个 [5 6 7 | 4 3 2 1]
反转后 n-k [5 6 7 | 1 2 3 4]   <- 答案
```

整体反转把「后 k 个」搬到了前面、把「前 n-k 个」搬到了后面，但两段内部的顺序也跟着倒了；再各自反转一次就把内部顺序修回来。所以本题 = `k %= n` + 调用三次 ex2 的 `reverseRange`。

`k %= n` 不是可选项：k 可以到 10^5 而 n 可以只有 1，不取模的话 `nums.begin() + k` 直接越界。

## 操作步骤

1. 按顺序填 `exercises/` 里的 TODO，每写完一个跑一次：`.\tools\run.ps1 189 ex1`（换成 ex2、ex3、ex4）。
2. 四个 exercise 全绿后写 `solution.cpp`，跑 `.\tools\run.ps1 189 solution`。
3. 本地通过后把 `class Solution { ... };` 整块粘到 LeetCode 提交。

## 复杂度目标

三次反转：时间 O(n)，额外空间 O(1)。ex4 的拷贝写法是 O(n) 时间 + O(n) 空间，也能 Accepted，但没打到 follow-up。

千万别写「转 1 步，重复 k 次」——那是 O(n·k)，k = 10^5 时必然 TLE。

## 易错点

- 忘记 `k %= n`。这是本题唯一的必踩点。
- 参数写成 `vector<int> nums`（少了 `&`）：编译通过，函数里改得热火朝天，调用方一个元素都没变。返回 void 的题目，这个错误不会有任何提示。
- 三次反转的顺序不能变：先整体，再前 k，再后 n-k。
- 用 `reverse(nums.begin() + l, nums.begin() + r + 1)` 时别忘了 `+ 1`——第二个迭代器指向「要反转的最后一个元素的下一个位置」。
- 本地 `main` 里每条断言前都要重建输入数组：上一次调用已经把它改掉了。

## 卡住了

别直接翻 `_reference/`。

