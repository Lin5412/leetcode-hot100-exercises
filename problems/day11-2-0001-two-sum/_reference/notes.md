# 1 参考解讲解

做完题再看。

## 整体思路

「找一对和为 target 的数」= 对每个 `nums[i]` 问一次「`target - nums[i]` 在左边出现过吗」。左边出现过什么，用一张 `值 -> 下标` 的哈希表记着，查一次是平均 O(1)，整体 O(n)。

## 逐段说明

```cpp
unordered_map<int, int> seen;
```
key 是数值，value 是它的下标。反过来（key 存下标）没有意义：你要按值查。

```cpp
for (int i = 0; i < (int)nums.size(); ++i) {
    int need = target - nums[i];
    if (seen.count(need)) return {seen.at(need), i};
    seen[nums[i]] = i;
}
```
三行的顺序就是全部：算搭档、查表、插自己。

- 查在插前，所以 `seen` 里只有严格靠左的元素，`{seen.at(need), i}` 两个下标必然不同，天然满足「同一个元素不能用两次」。
- `count` 返回 0 或 1，可以直接当条件用。查到之后用 `at` 取值；也可以写成 `auto it = seen.find(need); if (it != seen.end()) return {it->second, i};`，那样只查一次哈希，更快一点点。
- `seen[nums[i]] = i;` 遇到重复值会覆盖成更靠右的下标。本题保证唯一解，覆不覆盖都不影响；即便像 `[3,3]` 这样重复，第二个 3 查表时看到的仍是第一个 3 的下标 0。
- `return {seen.at(need), i};` 的花括号直接构造返回类型 `vector<int>`，不用写 `vector<int>(...)`。

```cpp
return {};
```
题目保证有解，走不到这里，但函数必须所有路径都有返回值，否则 `-Wall` 会警告。

## 复杂度

时间 O(n)，空间 O(n)（最坏整张表装下所有元素）。

## 关于 operator[] 的坑

`m[k]` 是一个「写」的接口：key 不存在时它会先默认构造一个值再返回引用。所以

```cpp
if (m[k] == 0) { ... }        // 这行会把 k 插进 m
if (m.count(k) == 0) { ... }  // 这行才是提问
```

ex1 的第二个任务就是把这个副作用变成可观测的：读一次不存在的 key，`size()` 就多 1。计数场景 `++freq[x]` 反过来利用了这个副作用——新 key 先被建成 0 再自增到 1，正是想要的。

## exercise 答案要点

- ex1：`m[keys[i]] = vals[i];` 建表，`if (m.count(q) == 0) return -1; return m.at(q);`。
- ex2：`++freq[x];` 计数；遍历 `for (auto& kv : freq) best = max(best, kv.second);`；distinct 个数直接 `(int)freq.size()`。
- ex3：`if (seen.count(nums[i])) return i;` 在 `seen[nums[i]] = i;` 之前。
