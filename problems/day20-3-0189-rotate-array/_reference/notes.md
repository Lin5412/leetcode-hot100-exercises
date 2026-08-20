# 189 参考解讲解

做完题再看。

## 整体思路

题面的 follow-up 说「至少有三种解法」，实际常见的是这三种：

1. **额外数组**（ex4）：`res[(i + k) % n] = nums[i]`，再 `nums = res;`。O(n) 时间、O(n) 空间，最好写。
2. **三次反转**（参考解）：O(n) 时间、O(1) 空间。
3. **环状置换**：从下标 0 出发，把每个元素直接甩到它的落点，被覆盖的那个元素接着甩，形成若干个环，环的个数是 `gcd(n, k)`。O(1) 空间但边界最难写，面试里不推荐。

参考解取第 2 种：代码短、没有边界陷阱、达标 follow-up。

## 逐段说明

```cpp
int n = (int)nums.size();
k %= n;
reverse(nums.begin(), nums.end());
reverse(nums.begin(), nums.begin() + k);
reverse(nums.begin() + k, nums.end());
```

`k %= n` 之后 k 落在 `0 .. n-1`，`nums.begin() + k` 一定合法。

k 为 0 时这三行不是空操作，但结果依然正确：整体反转一次，然后 `reverse(begin, begin)` 什么都不做，最后 `reverse(begin, end)` 又反转回去，净效果是恒等。所以不需要写 `if (k == 0) return;`（写了也没错，只是省了两趟扫描）。

`(int)nums.size()`：`size()` 返回无符号的 `size_t`，先转 `int` 再参与减法/比较，能避免「空容器时 `size() - 1` 变成天文数字」和有符号无符号比较告警这两类问题。本题 n ≥ 1，但习惯要一致。

## 为什么三次反转是对的

把数组看成两段：`A = nums[0 .. n-k-1]`，`B = nums[n-k .. n-1]`。右转 k 步要的结果是 `B A`。

记 `X'` 为 X 的反转。整体反转得到 `(A B)' = B' A'`；再把前 k 个（也就是 `B'`）反转得到 `B A'`；再把后 n-k 个（也就是 `A'`）反转得到 `B A`。

这个 `(AB)' = B'A'` 的技巧在字符串题里会反复出现（例如「翻转句子中的单词」）。

## 复杂度

时间 O(n)：三次反转一共扫过 2n 个元素。额外空间 O(1)：只用了几个下标。

## exercise 答案要点

- ex1：`int i = 0, j = (int)v.size() - 1; while (i < j) { swap(v[i], v[j]); ++i; --j; }`。
- ex2：一样的循环，直接拿参数 `l`、`r` 当游标用，不必另外声明变量。`l >= r` 时循环一次都不进，天然处理了空段。
- ex3：`return k % n;` 和 `return (i + k) % n;`。
- ex4：`vector<int> res(n); for (...) res[(i + k) % n] = nums[i]; nums = res;`。注意 `nums = res;` 这句不能少，否则改的只是局部变量。也可以写成 `nums.swap(res);`，少一次拷贝。
