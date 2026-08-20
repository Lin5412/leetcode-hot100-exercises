# 347 参考解讲解

做完题再看。

## 整体思路

两步，各自都是前面练过的东西：

1. 用 `unordered_map` 数出每个值出现了多少次（O(n)）；
2. 在这些 `{次数, 值}` 里取次数最大的 k 个 —— 这就是第 215 题，答案同样是「维护一个大小为 k 的小顶堆」。

唯一的新东西是堆里装的不再是 `int` 而是 `pair<int,int>`，而 `pair` 自带字典序的 `<`（先比 `.first`，相等再比 `.second`），所以只要把次数放在 `.first`，堆就自动按次数排序，不需要写比较器。

## 逐段说明

```cpp
unordered_map<int, int> freq;
for (int x : nums) ++freq[x];
```
`freq[x]` 在键不存在时会先插入一个 0 再返回引用，所以 `++freq[x]` 第一次遇到 x 也是对的。

```cpp
priority_queue<pair<int, int>, vector<pair<int, int>>。
               greater<pair<int, int>>> pq;
```
pair 版小顶堆。三个模板参数一个都不能省，写起来长，但结构和 `priority_queue<int, vector<int>, greater<int>>` 完全一样，只是把 `int` 换成 `pair<int,int>`。

```cpp
for (auto& [val, c] : freq) {
    pq.push({c, val});
    if ((int)pq.size() > k) pq.pop();
}
```
`for (auto& [val, c] : freq)` 是 C++17 的结构化绑定，等价于 `for (auto& kv : freq)` 加上 `kv.first` / `kv.second`，只是可读性好得多。注意遍历 `unordered_map` 的顺序是不确定的，本题不受影响（答案顺序任意，且题目保证不会有平局）。

`pq.push({c, val})` 里的顺序是本题的核心细节：**次数在前**。堆按 `.first` 排，所以堆顶永远是当前这 k 个里次数最少的那个，超员时把它 `pop()` 掉。

```cpp
while (!pq.empty()) {
    res.push_back(pq.top().second);
    pq.pop();
}
```
剩下的 k 个就是答案，取 `.second` 拿回原始的值。出来的顺序是次数从小到大，题目允许任意顺序，不用再翻转。

## 复杂度

设 n 为数组长度、m 为不同值个数（m ≤ n）。计数 O(n)，每个不同值一次 push 一次可能的 pop，堆高不超过 log k，合计 O(m log k)。总时间 O(n + m log k)，空间 O(m)。

## 其他写法

- **排序法**：把 `{次数, 值}` 全倒进 vector，`sort` 后取前 k 个（配 `greater<>()` 或反向遍历）。O(n + m log m)，代码最短，LeetCode 也能过，但不满足 follow up。
- **桶排序**，真正的 O(n)：次数的取值范围是 1..n，所以开 `vector<vector<int>> bucket(n + 1)`，把值扔进 `bucket[次数]`，再从后往前收集 k 个。适合把「值域有界就能用计数/桶代替比较排序」这个念头再强化一遍 —— 和 295 的 follow up 是同一个思路。

## exercise 答案要点

- ex1：`for (auto& [val, c] : freq) items.push_back({val, c});` 然后 `sort(items.begin(), items.end());`。pair 的默认 `<` 已经是「先比 first」，所以不用传比较器。
- ex2：`priority_queue<pair<int,int>> pq;` 直接 push 整个 pair，出堆顺序就是 `.first` 从大到小。
- ex3：
  ```cpp
  auto cmp = [](const pair<int,int>& a, const pair<int,int>& b) {
      return a.second > b.second;
  };
  priority_queue<pair<int,int>, vector<pair<int,int>>, decltype(cmp)> pq(cmp);
  ```
  两个必踩的坑：lambda 类型没有默认构造函数，所以 `pq(cmp)` 里的实参不能省；以及 `cmp(a,b)` 为 `true` 表示 a 排在 b **后面**出堆，所以写 `>` 得到的是「小的先出」，和 `sort` 里的语义正好相反。

  用它改写本题的话，就可以直接把 `{值, 次数}` 塞进堆、让比较器去看 `.second`，不必再把 pair 倒过来存。两种做法等价，参考解选了不写比较器的那种。
