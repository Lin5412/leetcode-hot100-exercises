# 42 参考解讲解

做完题再看。

## 整体思路

按列拆开算，见 README。第 `i` 列的水量是 `min(leftMax[i], rightMax[i]) - height[i]`，两个最大值都包含第 `i` 列自己，所以差值非负。

参考解取的是**前缀 / 后缀最大值数组**这一版：思路最直白，两遍递推加一遍求和，O(n) 时间、O(n) 空间。

## 逐段说明

```cpp
int n = (int)height.size();
if (n == 0) return 0;
```
题目保证 n ≥ 1，这个守卫是防御性的：没有它，下面的 `height[0]` 会越界。

```cpp
vector<int> leftMax(n), rightMax(n);
leftMax[0] = height[0];
for (int i = 1; i < n; ++i) leftMax[i] = max(leftMax[i - 1], height[i]);
```
`vector<int> leftMax(n)` 直接开出 n 个元素（值初始化为 0），之后一律用下标赋值，不涉及 `push_back`。递推的含义：`height[0..i]` 的最大值 = `height[0..i-1]` 的最大值和 `height[i]` 中较大者。

```cpp
rightMax[n - 1] = height[n - 1];
for (int i = n - 2; i >= 0; --i) rightMax[i] = max(rightMax[i + 1], height[i]);
```
镜像的一遍。计数器写 `int i`：写成 `size_t` 的话 `i >= 0` 永远成立，循环不会停。这是倒序循环最经典的坑。

```cpp
int total = 0;
for (int i = 0; i < n; ++i) total += min(leftMax[i], rightMax[i]) - height[i];
```
因为两个最大值都含第 i 列自己，`min(...) >= height[i]` 恒成立，这里不需要再 `max(0, ...)`。

变量名叫 `total` 不叫 `sum`：短名字容易和 std 里的符号撞上，一旦漏写类型，报错会指向莫名其妙的地方。

高度最大 1e5，列数最大 2e4，总水量上界约 2e9……实际上不可能取到（水量受最矮边界限制），LeetCode 的数据保证结果在 `int` 内，用 `int` 即可。

## 复杂度

时间 O(n)（三遍线性扫描），额外空间 O(n)（两个辅助数组）。

## 另外两种解法

### 双指针，O(1) 空间

这题排在 Two Pointers 分组里，指的就是这个解法。核心观察：如果 `height[l] < height[r]`，那么**左侧的水量已经可以定下来**了——右边存在一根不低于 `height[r] > height[l]` 的柱子，说明第 l 列的右边界一定不低于左边界，于是 `min(leftMax, rightMax) == leftMax`，右边具体多高根本不影响。

```cpp
int l = 0, r = n - 1, leftMax = 0, rightMax = 0, total = 0;
while (l < r) {
    if (height[l] < height[r]) {
        leftMax = max(leftMax, height[l]);
        total += leftMax - height[l];
        ++l;
    } else {
        rightMax = max(rightMax, height[r]);
        total += rightMax - height[r];
        --r;
    }
}
```
时间仍是 O(n)，空间降到 O(1)。它和 #11 的贪心是同一个味道：比较两端，动较矮的那边。代价是正确性论证绕一圈，写的时候也更容易把 `leftMax` 的更新时机搞错。

### 单调栈，O(n) 时间

维护一根高度递减的栈（存下标）。遇到比栈顶高的柱子时，弹出栈顶当作「坑底」，新的栈顶是左边界、当前柱子是右边界，接一层横向的水：

```cpp
while (!st.empty() && height[st.top()] < height[i]) {
    int bottom = st.top(); st.pop();
    if (st.empty()) break;
    int width = i - st.top() - 1;
    int depth = min(height[st.top()], height[i]) - height[bottom];
    total += width * depth;
}
st.push(i);
```
注意它是**横着一层一层**加水，和前两种「竖着一列一列」加不一样。骨架跟 #739、#84 完全同构，做完那两题之后可以回来把这段读通。

三种解法都是 O(n) 时间，面试里给出任意一种都够；前缀数组版最好写对，双指针版最省空间。

## exercise 答案要点

- ex1：`int best = 0; for (int i = lo; i <= hi; ++i) best = max(best, v[i]); return best;`。`best` 从 0 起步，空区间自然返回 0。
- ex2：`return max(0, min(leftMax, rightMax) - height);`；求和版就是对每个下标调用它并累加。
- ex3：正序 `res[i] = max(res[i-1], v[i])`，倒序 `res[i] = max(res[i+1], v[i])`，两边都要先给端点赋初值，并且都要挡住空输入。
