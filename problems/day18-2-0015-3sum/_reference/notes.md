# 15 参考解讲解

做完题再看。

## 整体思路

排序 → 固定最小的那个数 → 在它右边的有序区间里用相向双指针找两数之和。排序做了两件事，缺一不可：

1. 让双指针能靠「和太小往右、太大往左」单调收缩，把找配对从 O(n) 降到均摊 O(1)；
2. 让相等的元素挨在一起，于是去重只需要比较相邻元素。

## 逐段说明

```cpp
sort(nums.begin(), nums.end());
```
原地升序，返回 void。签名是 `vector<int>& nums`，改的就是调用方的数组，题目允许。

```cpp
for (int i = 0; i + 2 < n; ++i) {
    if (nums[i] > 0) break;
    if (i > 0 && nums[i] == nums[i - 1]) continue;
```
`i + 2 < n` 保证右边还剩至少两个元素。

`nums[i] > 0` 时可以直接 `break`：数组已升序，最小的那个都大于 0，三个正数不可能加出 0。这是纯剪枝，删掉也对，但它让全正数组的用例瞬间返回。

`i > 0 && nums[i] == nums[i - 1]` 是外层去重。注意是跟**前一个**比而不是跟后一个比：跟后一个比会把这个值的第一次出现也跳掉，`[0,0,0]` 就会返回空。

```cpp
int l = i + 1, r = n - 1;
while (l < r) {
    int total = nums[i] + nums[l] + nums[r];
```
变量名用 `total` 而不是 `sum` / `count` / `max`：那几个名字在 `using namespace std;` 之下会跟 std 里的同名符号打架，一旦忘了写类型，报错信息会指向完全无关的地方。

```cpp
    if (total < 0) ++l;
    else if (total > 0) --r;
    else {
        res.push_back({nums[i], nums[l], nums[r]});
        ++l; --r;
        while (l < r && nums[l] == nums[l - 1]) ++l;
        while (l < r && nums[r] == nums[r + 1]) --r;
    }
```
命中之后先各挪一格，再跳过重复。这里比较的是 `nums[l] == nums[l - 1]`（刚用过的那个）和 `nums[r] == nums[r + 1]`，因为指针已经挪过了。两个 while 的守卫 `l < r` 防止越界。

三元组内部天然升序（`nums[i] <= nums[l] <= nums[r]`），所以不用再排序就能保证同一组值只有一种写法。

## 复杂度

时间 O(n²)：排序 O(n log n) 被后面的 O(n²) 吃掉。空间 O(1) 额外（`sort` 内部 O(log n) 栈，返回值不计）。

## 其他解法

- **哈希表**：固定 i 之后用 `unordered_set` 找 `-nums[i]-nums[j]`。同样 O(n²)，但去重要额外维护，代码更长，常数更大。
- **暴力三重循环 + set 去重**：O(n³)，n = 3000 时约 2.7e10，必 TLE。

排序 + 双指针是这题的标准答案，也是 4Sum、最接近的三数之和等一整族题目的模板。

## exercise 答案要点

- ex1：`sort(v.begin(), v.end()); return v;`（形参本身就是副本，不用手动拷）；`res.push_back({v[i], v[i+1], v[i+2]});`。
- ex2：三分支 `total < target` / `> target` / `== target`，命中时 `++l; --r;`。
- ex3：任务 1 是 `if (i > 0 && v[i] == v[i-1]) continue;`；任务 2 是 `while (j + 1 < n && v[j+1] == v[i]) ++j; return j + 1;`。
