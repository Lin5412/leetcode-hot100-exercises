# 128 参考解讲解

做完题再看。

## 整体思路

去重后把所有值看成数轴上的点，它们自然分成若干「极大连续段」。答案就是最长段的长度。难点不在于怎么数，而在于**怎么保证不重复数**：只允许从段的起点出发。

## 逐段说明

```cpp
unordered_set<int> seen(nums.begin(), nums.end());
```
迭代器对构造，一行完成「装进哈希表 + 去重」。这是把任意容器转成 set 的标准写法，和 `sort(v.begin(), v.end())` 是同一套迭代器对约定。

```cpp
for (int x : seen) {
    if (seen.count(x - 1) > 0) continue;
```
遍历 **set** 而不是 `nums`：重复值只会被访问一次。`continue` 这一行就是整道题的核心——`x - 1` 存在说明 x 挂在别人的段中间，那一段会由它真正的起点负责统计，这里直接跳过。

```cpp
    int len = 0;
    int cur = x;
    while (seen.count(cur) > 0) {
        ++len;
        ++cur;
    }
    best = max(best, len);
}
```
从起点往上数到断裂为止。写成 `int len = 1; int cur = x; while (seen.count(cur + 1)) { ++cur; ++len; }` 也一样，只是初值和判断的偏移换了个位置，选自己不容易写错的那种。

## 为什么是 O(n)

外层循环跑 O(n) 次（集合大小）。内层 while 只在 x 是段起点时才推进，而一个元素只可能属于唯一一段、只会在那一段的统计中被访问一次。因此所有内层迭代的总和不超过 n，总时间 O(n)。这是**均摊分析**，不是「两层循环所以 O(n²)」——如果去掉起点判据，最坏情况（比如 `1..n` 全在）确实会退化成 O(n²)。

空间 O(n)，即那个集合。

## 其他解法

- 排序后线性扫（跳过重复、遇到断裂重置计数）：O(n log n)，写起来更直观，LeetCode 也能过，但不满足题面要求的 O(n)。
- 并查集：把 x 和 x+1 合并，答案是最大连通块的大小。能做，但对这题是杀鸡用牛刀。

## exercise 答案要点

- ex1：`unordered_set<int> seen(nums.begin(), nums.end());` 之后 `for (int x : seen) total += x;`；`containsValue` 是 `return seen.count(x) > 0;`。
- ex2：`if (seen.count(x - 1) == 0) out.push_back(x);`，遍历的是 set。
- ex3：`while (seen.count(cur) > 0) { ++len; ++cur; }`，`start` 不存在时循环一次都不进，自然返回 0。
