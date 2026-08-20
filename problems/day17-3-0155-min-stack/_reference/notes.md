# 155 参考解讲解

做完题再看。

## 整体思路

两个同步增长的栈：`values` 存实际数据，`mins` 的第 i 层存"`values` 的第 0..i 层的最小值"。于是 `getMin()` 就是 `mins.top()`，O(1)；`pop()` 同时弹两边，最小值自动回退到上一层的值。

参考解用的是"等高栈"写法：每次 push 都往 `mins` 里压一个数（要么是新的最小值，要么是重复一遍旧的最小值）。这样两个栈的高度永远相等，pop 无脑弹两次，不会错位。

## 逐段说明

```cpp
values.push(value);
if (mins.empty() || value <= mins.top()) {
    mins.push(value);
} else {
    mins.push(mins.top());
}
```
`mins.empty()` 放在 `||` 左边，靠短路求值保证第一次 push 时不会去读空栈的 `top()`。这是 C++ 里处理"容器可能为空"的标准写法，和先写一个 if 判空是等价的。

`<=` 而不是 `<` 是本题最容易错的一处。push -2、push -2 之后，如果第二个 -2 没被记进 `mins`，那么 pop 一次就会把仅有的那份最小值弹走，`getMin()` 返回 0 或别的旧值。相等时也压进去，每一层都有自己的一份，pop 才对得上。

```cpp
values.pop();
mins.pop();
```
两个栈高度相等，所以无脑同步弹。这是等高栈写法的全部好处。

```cpp
return mins.top();
```
`getMin()` 一行，O(1)，题目要求的重点。

## 另一种写法：省空间的非等高栈

只在 `value <= mins.top()` 时才压 `mins`，pop 时只在 `values.top() == mins.top()` 时才弹 `mins`：

```cpp
void pop() {
    if (values.top() == mins.top()) mins.pop();
    values.pop();
}
```
最坏情况空间一样是 O(n)（严格递减的输入），平均更省。但顺序很要命：必须先比较、再弹 `values`，写反了就是拿弹完之后的栈顶去比。等高栈写法不存在这个陷阱，先掌握它。

## 复杂度

四个操作都是 O(1)。空间 O(n)。

## 关于设计题

这类题（#155、#295、#146、#208）的通用套路是同一句话：**先确定要维护的不变量，然后检查每一个会改变状态的方法有没有维护它**。这里的不变量是"`mins` 和 `values` 等高，且 `mins.top()` 是当前全部元素的最小值"。`push` 和 `pop` 都改变状态，所以两个都要写维护逻辑；`top` 和 `getMin` 只读，不用。

ex2 的 SumStack 就是这个套路的最小样本：`total` 在 push 里加、在 pop 里减，漏掉任何一边，对象都会在后面某一步静默给出错误答案。

## exercise 答案要点

- ex1：`int low = v[0];` 起手（不能起手 0，值可以是负的），循环里 `if (x < low) low = x;` 再 `res.push_back(low);`。空 vector 要先挡掉。
- ex2：`push` 里 `values.push(value); total += value;`；`pop` 里 `total -= values.top(); values.pop();`——顺序不能反，`values.pop()` 之后就读不到那个值了。
