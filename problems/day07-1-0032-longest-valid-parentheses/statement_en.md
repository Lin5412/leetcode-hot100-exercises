# 32. Longest Valid Parentheses

- Difficulty: Hard
- Group: Dynamic Programming
- Link: https://leetcode.com/problems/longest-valid-parentheses/
- Tags: string, dynamic-programming, stack, bracket-sequences

## Statement

Given a string containing just the characters `'('` and `')'`, return *the length of the longest valid (well-formed) parentheses **substring*.

 

**Example 1:**

```
Input: s = "(()"
Output: 2
Explanation: The longest valid parentheses substring is "()".
```

**Example 2:**

```
Input: s = ")()())"
Output: 4
Explanation: The longest valid parentheses substring is "()()".
```

**Example 3:**

```
Input: s = ""
Output: 0
```

 

**Constraints:**

- `0 <= s.length <= 3 * 10^4`

- `s[i]` is `'('`, or `')'`.

## Example testcases (raw)

```
"(()"
")()())"
""
```

## LeetCode C++ signature

```cpp
class Solution {
public:
    int longestValidParentheses(string s) {
        
    }
};
```
