# 20 参考解讲解

做完题再看。

## 整体思路

遇到左括号就压栈；遇到右括号就看栈顶是不是它对应的左括号，是就弹掉，否则立刻返回 false。字符串走完后栈必须是空的。

## 逐段说明

```cpp
if (c == '(' || c == '[' || c == '{') {
    st.push(c);
    continue;
}
```
输入保证只有六种字符，所以"不是左括号"就是"右括号"，不需要第三个分支。

```cpp
if (st.empty()) return false;
char opened = st.top();
st.pop();
```
第一种失败方式：右括号来了但没有任何未闭合的左括号（对应 ex2 里计数器变负）。这个 `empty()` 检查必须在 `top()` 之前，否则是未定义行为。

变量名用 `opened` 不用 `open`：MinGW 的头文件里有全局的 `open`（POSIX 文件接口），起冲突时报错信息会指向完全无关的地方。避开这类常见名字是个便宜的好习惯，和 `count` / `min` / `max` 同理。

```cpp
if (c == ')' && opened != '(') return false;
if (c == ']' && opened != '[') return false;
if (c == '}' && opened != '{') return false;
```
三行朴素的配对检查。也可以写成一张表：

```cpp
static const unordered_map<char, char> match = {{')', '('}, {']', '['}, {'}', '{'}};
if (opened != match.at(c)) return false;
```
注意 `static const` 的容器只能用 `.at()`，不能用 `[]`——`operator[]` 在键不存在时要插入元素，因此没有 const 版本。这个坑 day 1 的 #17 已经踩过一次。三行 if 在这里更直白，两种都可以。

```cpp
return st.empty();
```
第二种失败方式：还有没闭合的左括号（对应 ex2 里计数器结束时非零）。漏掉这一句，`"((("` 会被判成合法。

## 复杂度

时间 O(n)，每个字符最多一次 push 和一次 pop。空间 O(n)，最坏是全部左括号。

## 为什么必须是栈

ex2 里已经论证过：一种括号时所有左括号可互换，一个计数器就够。三种括号时，`")"` 到底该匹配谁取决于**最近一个尚未闭合的左括号是什么**，"最近未处理的" + "处理完就作废" 正是栈的定义。反例 `"([)]"`：三种计数器各自都能配平，但它不合法，所以任何只计数的方案都救不回来，顺序信息必须显式保存。

## exercise 答案要点

- ex1：`while (!st.empty()) { res.push_back(st.top()); st.pop(); }` —— 读一句、删一句。`sumAfterPops` 的弹出循环要带 `&& !st.empty()`。
- ex2：`depth` 加减，减完立刻查 `< 0`，最后 `return depth == 0;`。查负数的时机很重要：放到循环外面就分辨不出 `")("` 和 `"()"`。
