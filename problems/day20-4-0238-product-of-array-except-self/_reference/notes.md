# 238 参考解讲解

做完题再看。

## 整体思路

`answer[i]` = （i 左边所有元素的乘积）×（i 右边所有元素的乘积）。左右两块各用一趟线性扫描算出来，就绕开了除法，也绕开了 O(n²)。

最直白的写法是开两个数组：

```cpp
vector<int> pre(n, 1), suf(n, 1);
for (int i = 1; i < n; ++i) pre[i] = pre[i - 1] * nums[i - 1];
for (int i = n - 2; i >= 0; --i) suf[i] = suf[i + 1] * nums[i + 1];
vector<int> res(n);
for (int i = 0; i < n; ++i) res[i] = pre[i] * suf[i];
```

这就是 ex1 + ex2 拼起来，完全正确，O(n) 时间 + O(n) 额外空间。

## 参考解：把两个数组压成一个数组加一个标量

```cpp
int n = (int)nums.size();
vector<int> res(n, 1);
int run = 1;
for (int i = 0; i < n; ++i) {
    res[i] = run;
    run *= nums[i];
}
run = 1;
for (int i = n - 1; i >= 0; --i) {
    res[i] *= run;
    run *= nums[i];
}
return res;
```

第一趟：`res` 装的正是 `pre`。注意 `res[i] = run;` 在 `run *= nums[i];` **之前**——存的是「还没吃进 `nums[i]`」的那个值，也就是 i 左边的乘积。

第二趟：`run` 从右往左重新累积后缀积，同样是先用后乘，`res[i] *= run;` 把后缀积就地乘进前缀积。

于是 `suf` 数组被一个 int 取代了。返回值不计入额外空间，所以这是 O(1) 额外空间，打满 follow-up。

## 0 为什么不用特判

假设 `nums = {1, 0, 3, 4}`：

- i = 1（那个 0 本身）：左边乘积 1，右边乘积 12，答案 12。
- 其余位置：左边或右边必然包含那个 0，乘出来就是 0。

有两个及以上 0 时，任何位置的左右两侧至少还剩一个 0，全部答案为 0。前缀/后缀积的写法从不去「除以 0」，所以这些情况自动正确。这正是题目禁止除法的用意。

## 复杂度

时间 O(n)：两趟扫描。额外空间 O(1)（不含返回的 `res`）。

## exercise 答案要点

- ex1：`vector<int> out(n, 1); int run = 1; for (int i = 0; i < n; ++i) { out[i] = run; run *= nums[i]; }`
- ex2：同一个循环倒着走，`for (int i = n - 1; i >= 0; --i)`。下标必须是 `int`：`size_t` 是无符号的，`i >= 0` 恒真，循环永远不会结束。
