// 155. Min Stack
// https://leetcode.com/problems/min-stack/
//
// A design problem: there is no single function to fill, there are five method
// bodies (and possibly one more member). Fill them in, run
// `.\tools\run.ps1 155 solution`, then paste the whole `class MinStack { ... };`
// (not the main below) into LeetCode.
//
// LeetCode calls pop(), top() and getMin() only on a non-empty stack, so you do
// not need any guard against an empty MinStack.

#include "check.h"

class MinStack {
public:
    MinStack() {
        // Nothing to do: a stack member is already empty when the object is
        // built. The empty constructor is here because LeetCode's signature
        // declares one.
    }

    void push(int value) {
        // TODO: keep the second stack in step, and mind the case value == getMin()
        // >>>
        values.push(value);
        if (mins.empty() || value <= mins.top()) {
            mins.push(value);
        } else {
            mins.push(mins.top());
        }
        // <<<
    }

    void pop() {
        // TODO: whatever push added, remove
        // >>>
        values.pop();
        mins.pop();
        // <<<
    }

    int top() {
        // TODO: the most recently pushed value
        // >>>
        return values.top();
        // <<<
        // STUB: return -1;
    }

    int getMin() {
        // TODO: O(1), no loop, no scan
        // >>>
        return mins.top();
        // <<<
        // STUB: return -1;
    }

private:
    stack<int> values;
    // >>>
    stack<int> mins;
    // <<<
};

int main() {
    MinStack ms;
    ms.push(-2);
    ms.push(0);
    ms.push(-3);
    EXPECT_EQ(ms.getMin(), -3);
    ms.pop();
    EXPECT_EQ(ms.top(), 0);
    EXPECT_EQ(ms.getMin(), -2);
    ms.push(-2);
    EXPECT_EQ(ms.getMin(), -2);
    ms.pop();
    EXPECT_EQ(ms.getMin(), -2);
    ms.pop();
    EXPECT_EQ(ms.top(), -2);
    EXPECT_EQ(ms.getMin(), -2);

    MinStack up;
    up.push(1);
    up.push(2);
    up.push(3);
    EXPECT_EQ(up.getMin(), 1);
    up.pop();
    EXPECT_EQ(up.top(), 2);
    EXPECT_EQ(up.getMin(), 1);
    CHECK_REPORT();
}
