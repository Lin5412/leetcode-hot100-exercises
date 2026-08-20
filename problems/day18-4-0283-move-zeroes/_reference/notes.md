# 283 参考解讲解

做完题再看。

## 整体思路

两遍线性扫描：第一遍把非 0 元素按原顺序压到数组前段，第二遍把剩下的格子填 0。

第一遍是「原地压缩」的通用模板：一个 `read` 下标遍历全部元素，一个 `write` 下标指向下一个保留位置。因为保留的元素只会被往前搬（`write <= read` 恒成立），被覆盖的格子一定是已经读过的，不会丢数据。

## 逐段说明

```cpp
int write = 0;
for (int read = 0; read < (int)nums.size(); ++read) {
    if (nums[read] != 0) {
        nums[write] = nums[read];
        ++write;
    }
}
```
`write` 只在保留元素时前进，所以循环结束时它正好等于非 0 元素的个数。`(int)nums.size()` 的强转是为了和 `int read` 同类型比较，避免 `-Wall` 的符号比较告警。

当数组里一个 0 都没有时，这段会执行 `nums[i] = nums[i]` 这样的自我赋值——正确但多余，follow-up 的优化点就在这里。

```cpp
for (int i = write; i < (int)nums.size(); ++i) nums[i] = 0;
```
收尾。`write` 已经等于非 0 元素个数，所以从它开始到末尾全是要清掉的残留。若 `write == nums.size()`（没有 0），循环体一次都不执行，不需要特判。

## 复杂度

时间 O(n)（两遍扫描），额外空间 O(1)。

## follow-up：一遍搞定

```cpp
int write = 0;
for (int read = 0; read < (int)nums.size(); ++read) {
    if (nums[read] != 0) {
        swap(nums[write], nums[read]);
        ++write;
    }
}
```
把「复制 + 最后清零」换成「交换」：非 0 元素换到前面的同时，把那个位置原来的 0 换到了后面，尾部自动就是 0。写操作次数更少，复杂度不变。`read == write` 时 `swap` 自己和自己，也是正确的。

两种写法在 LeetCode 上都是 0 ms 级别，选自己看得懂的那种。

## exercise 答案要点

- ex1：`for (int i = 0; i < (int)v.size(); ++i) v[i] = v[i] * 2;`；`swap(v[i], v[j]);`。void 函数不需要 return。
- ex2：`if (v[read] != 0) { v[write] = v[read]; ++write; }`，返回 `write`。注意它故意不清尾巴，所以 `{0,1,0,3,12}` 会变成 `{1,3,12,3,12}`。
- ex3：`for (int i = start; i < (int)v.size(); ++i) v[i] = value;`，`start == size()` 时天然什么都不做。
