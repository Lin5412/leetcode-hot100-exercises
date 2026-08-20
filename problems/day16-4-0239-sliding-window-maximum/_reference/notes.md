# 239 参考解讲解

做完题再看。

## 整体思路

维护一个 `deque<int> idx`，里面存**下标**，并保证两个不变量：

- 下标本身从队首到队尾递增（天然成立，因为只从队尾 push 当前的 `i`）；
- 对应的值从队首到队尾非递增，即 `nums[idx[0]] >= nums[idx[1]] >= ...`。

于是队首就是当前窗口的最大值的下标。每一步做三件事：维护队尾单调性、扔掉过期的队首、窗口满了就记录 `nums[idx.front()]`。

## 逐段说明

```cpp
while (!idx.empty() && nums[idx.back()] < nums[i]) idx.pop_back();
idx.push_back(i);
```
维护单调性。`nums[idx.back()]` 比 `nums[i]` 小意味着它已经"被 i 压死"：任何还含它的窗口必定也含 i，而 i 更大，所以它永远不会再是答案，弹掉不损失信息。用 `<` 而不是 `<=`，相等的下标都留着——留着也不影响正确性（队首仍是最大值），但少一次弹出，也少一个"相等时到底该留谁"的陷阱。

```cpp
if (idx.front() <= i - k) idx.pop_front();
```
窗口是 `[i-k+1, i]`，所以下标 `<= i-k` 的已经滑出去了。这里用 `if` 就够，不需要 `while`：每次 `i` 只前进一格，最多只有一个下标刚刚过期。写成 `while` 也对，不会更慢。

注意顺序：先 push 再检查过期。反过来先检查也行，但要保证检查用的是同一个 `i`。

```cpp
if (i >= k - 1) res.push_back(nums[idx.front()]);
```
前 `k-1` 步窗口还没填满，不产生答案。`i == k-1` 时第一个窗口刚好满，往后每步一个答案，总共 `n - k + 1` 个。

```cpp
int n = (int)nums.size();
```
`size()` 返回 `size_t`（无符号）。这里必须转成 `int`，因为循环里要算 `i - k`，无符号数减法会在负数处回绕成一个巨大的正数，`idx.front() <= i - k` 就永远为真了。这是本题最隐蔽的一个坑。

## 复杂度

每个下标最多被 push 一次、pop 一次，所以尽管代码里有 while，总的弹出次数不超过 n，时间 O(n)。空间 O(k)：队列里的下标都在当前窗口内。

## 为什么不用 priority_queue

`priority_queue` 能 O(1) 取最大，但不能删除任意元素，只能弹堆顶。窗口左移时"刚滑出去的那个元素"一般不在堆顶，删不掉。可行的写法是存 `pair<int,int>{值, 下标}`，取堆顶前先反复检查堆顶下标是否过期、过期就弹——这叫懒删除，能 AC，复杂度 O(n log n)，空间最坏 O(n)。单调队列在各方面都更好，而且短。

## exercise 答案要点

- ex1：`deque<int> dq(v.begin(), v.end());` 可以直接从 vector 构造；导出用 `vector<int>(dq.begin(), dq.end())`。`trim` 的两个循环里都要带 `&& !dq.empty()`。
- ex2：`while (!dq.empty() && dq.back() < x) dq.pop_back();` 然后 `dq.push_back(x);`。task 2 只是在这之后加一句 `res.push_back(dq.front());`。
- ex3：task 1 是把 ex2 的比较换成 `nums[idx.back()] < nums[i]`；task 2 是 `while (!idx.empty() && idx.front() < left) idx.pop_front();`。两个 task 合起来就是 solution 的循环体。
