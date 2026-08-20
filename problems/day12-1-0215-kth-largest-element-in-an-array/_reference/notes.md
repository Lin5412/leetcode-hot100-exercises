# 215 参考解讲解

做完题再看。

## 整体思路

要第 k 大，就只需要知道「最大的那 k 个」是谁，其余 n-k 个再大再小都无关。维护一个**容量为 k 的小顶堆**：堆里永远是目前见过的最大的 k 个，堆顶是这 k 个里最小的那个 —— 正好就是第 k 大。

小顶堆而不是大顶堆的原因：要淘汰的是「当前这 k 个里最差的」，所以必须让最小的那个待在能一眼看到、一步删掉的位置上，也就是堆顶。

## 逐段说明

```cpp
priority_queue<int, vector<int>, greater<int>> pq;
```
三个模板参数是「元素类型、底层容器、比较器」。默认的 `less<int>` 给的是大顶堆，`greater<int>` 才是小顶堆。这一行没有简写，背下来。

```cpp
for (int x : nums) {
    pq.push(x);
    if ((int)pq.size() > k) pq.pop();
}
```
先无脑塞，再看超没超员。超了就 `pop()` 掉堆顶（当前最小的那个），于是堆里始终是「见过的最大的 k 个」。`pq.size()` 是 `size_t`，和 `int k` 直接比会被 `-Wall` 的 `-Wsign-compare` 抓住，所以加了 `(int)`。

```cpp
return pq.top();
```
题目保证 `1 <= k <= nums.size()`，循环结束后堆里恰好有 k 个元素，所以这里不需要判空。

## 复杂度

时间 O(n log k)：n 次插入，每次堆高不超过 log k。空间 O(k)。

## 另一种同样合格的写法

```cpp
priority_queue<int> pq(nums.begin(), nums.end());
for (int i = 0; i < k - 1; ++i) pq.pop();
return pq.top();
```
迭代器区间构造是 O(n) 的建堆（就是 CS225 里自底向上的 heapify），然后弹掉 k-1 个。时间 O(n + k log n)，空间 O(n)。k 很小时这个更快，k 接近 n 时前一种更省内存。两种都是正常人会写的代码。

## 再进阶（看看就好，不必写）

- `nth_element(nums.begin(), nums.begin() + k - 1, nums.end(), greater<int>());` 之后 `nums[k-1]` 就是答案。这是标准库内置的 quickselect，平均 O(n)。
- 手写 quickselect 也是平均 O(n)，但最坏 O(n²)，LeetCode 上这题的用例专门卡过朴素 quickselect，要随机选 pivot 才稳。堆的写法没有这个风险。

## exercise 答案要点

- ex1：`priority_queue<int> pq(v.begin(), v.end());` 然后 `while (!pq.empty()) { out.push_back(pq.top()); pq.pop(); }`。`topThree` 的循环条件是 `!pq.empty() && out.size() < 3`，两个条件缺一不可 —— 只判个数会在元素不足时对空堆调 `top()`。
- ex2：把 ex1 的第一行换成 `priority_queue<int, vector<int>, greater<int>> pq(v.begin(), v.end());`，其余一模一样。
