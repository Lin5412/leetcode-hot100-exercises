# 287 参考解讲解

做完题再看。

## 整体思路

把数组读成一张「每个节点恰好一条出边」的图：节点是下标 `0 .. n`，从 i 连一条边到 `nums[i]`。因为所有值都在 `1 .. n`，这条边永远指向合法下标，走下去既走不出数组也停不下来，节点又是有限的，所以从任何点出发最终一定进入一个环。

再看重复的值 d：至少有两个不同的下标 i、j 满足 `nums[i] == nums[j] == d`，也就是有至少两条边指向节点 d。一个「入度 ≥ 2」的节点，正是环的入口——沿路径第一次踏进环的那个点。而节点 d 的下标就是 d 这个数本身。于是：

> **重复的数 = 从下标 0 出发的这条路径的入环点。**

下标 0 一定在环外：所有值 ≥ 1，没有边指向 0。所以从 0 出发一定是「一段直路 + 一个环」的标准形状，Floyd 的两阶段可以原样使用。

## 逐段说明

```cpp
int slow = nums[0];
int fast = nums[nums[0]];
while (slow != fast) {
    slow = nums[slow];
    fast = nums[nums[fast]];
}
```

第一阶段。两个指针概念上都从下标 0 出发，slow 每轮 1 步、fast 每轮 2 步；初始化时直接写成「已经走了 1 步 / 2 步」，是为了避开「一开始就相等所以循环立即结束」。fast 每轮追近 slow 一个身位，进环后一圈之内必然追上。这里不需要任何 null 判断，这是数组版比链表版还简单的地方。

```cpp
slow = 0;
while (slow != fast) {
    slow = nums[slow];
    fast = nums[fast];
}
return slow;
```

第二阶段。slow 回到下标 0，fast 留在相遇点，两个**同速**前进，会合处就是入环点。

## 距离恒等式（为什么第二阶段成立）

设从起点到入环点 a 步，从入环点到相遇点 b 步，环长 L。相遇时 slow 走了 `a + b`，fast 走了 `2(a + b)`，两者之差是整数圈：

```
2(a + b) - (a + b) = a + b = mL     (m 为正整数)
```

于是 `a = mL - b`。从相遇点再走 a 步，等于走了 `mL - b` 步，恰好补满 m 圈回到入环点；从下标 0 走 a 步，按定义也到入环点。两边同时出发、同样速度，必然在入环点会合。

这和 #142 Linked List Cycle II 是同一段推导，只是 `next` 指针换成了 `nums[...]` 的下标跳转。

## 另一种解法：对值域二分

不修改数组、常数空间的另一条路，思路完全不同：

```cpp
int lo = 1, hi = (int)nums.size() - 1;
while (lo < hi) {
    int mid = lo + (hi - lo) / 2;
    int hits = 0;
    for (int x : nums) if (x <= mid) ++hits;
    if (hits > mid) hi = mid; else lo = mid + 1;
}
return lo;
```

鸽巢原理：如果 `<= mid` 的元素个数超过 mid 个，那重复的数必在 `[lo, mid]` 里。时间 O(n log n)、空间 O(1)，写起来比 Floyd 更不容易错，面试里说得清楚同样加分。二分的是**值域**而不是下标，这个套路（「二分答案」）在别的题里也常见。

## 复杂度

参考解：时间 O(n)（两阶段各自线性），额外空间 O(1)，数组只读不写。

## exercise 答案要点

- ex1：`int cur = start; for (int t = 0; t < steps; ++t) cur = nums[cur]; return cur;`
- ex2：见上面的第一阶段。相遇点具体落在环上哪个节点取决于初始化方式，所以 exercise 只校验「它在环上」。
- ex3：`int p = 0, q = meet; while (p != q) { p = nums[p]; q = nums[q]; } return p;`
