# 46 参考解讲解

做完题再看。

## 整体思路

排列关心顺序，所以每一层都要能看到全部 n 个元素，只是不能重复取已经用掉的那个。用一个与 `nums` 等长的 `vector<bool> used` 记录哪些下标已被占用即可。深度到 n 时 `path` 就是一个完整排列。

和第 39 题的对照值得记牢：
- 组合（39）：不看顺序 → 用 `start` 强制只向后走。
- 排列（46）：看顺序 → 每层全扫，用 `used` 排除已取。

## 逐段说明

```cpp
vector<bool> used(n, false);
```
`vector<T> v(count, value)` 这个构造函数在 51 题造棋盘时还会再用一次。

```cpp
function<void()> dfs = [&]() {
    if ((int)path.size() == n) { res.push_back(path); return; }
```
连 `depth` 参数都不需要，因为 `path.size()` 本身就是深度。

```cpp
    for (int i = 0; i < n; ++i) {
        if (used[i]) continue;
        used[i] = true;
        path.push_back(nums[i]);
        dfs();
        path.pop_back();
        used[i] = false;
    }
```
两个「选」的动作、两个「撤销」的动作，顺序对称。撤销必须写在递归之后，且两个都不能漏。

## 复杂度

叶子 n! 个，每个拷贝一个长度 n 的 vector，时间 O(n · n!)。额外空间 O(n)（`path` + `used` + 递归栈）。

## 另一种写法：交换法

不用 `used`，直接在 `nums` 上交换：

```cpp
function<void(int)> dfs = [&](int k) {
    if (k == n) { res.push_back(nums); return; }
    for (int i = k; i < n; ++i) {
        swap(nums[k], nums[i]);
        dfs(k + 1);
        swap(nums[k], nums[i]);
    }
};
```

更短、常数更小，但产出的顺序不是字典序，而且元素有重复时处理起来更绕。两种都见过就行，本题任选。

## exercise 答案要点

- ex1：下标循环 `if (!used[i]) res.push_back(nums[i]);`；task 2 用 `count(used.begin(), used.end(), true)` 数被标记的个数。
- ex2：`used` + 递归，`depth == n` 时 `++total`。用 n! 自查：1, 2, 6, 24, 720。
