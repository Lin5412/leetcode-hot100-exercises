// Exercise 155-2  --  a class that keeps derived state in sync with a stack
//
// SumStack is a stack that also answers "the sum of everything in me" in O(1).
// The pattern is the one #155 needs: a container member, plus extra state that
// EVERY mutating method has to update. Miss the update in pop() and the object
// silently goes wrong later, which is the classic bug in design problems.
//
// This exercise is the easy half on purpose: a sum can be maintained with a single
// int, because removing x from the total is just total -= x. Ask yourself while
// you write it why the same trick fails for a minimum -- when you pop the
// smallest element, no arithmetic recovers the previous minimum. That question
// is the whole of #155, and exercise 1 is the answer.
//
// TIPS
//   stack<int> values;             a container as a class member; it is empty
//                                  when the object is constructed, so you do not
//                                  need to write a constructor
//   values.push(x);  values.pop();  values.top();  values.empty();
//   int total = 0;                 a member with a default initialiser
//   int x = values.top();          read before you pop, pop returns nothing
//   values.pop();
//   Every method that changes `values` must also change `total`.

#include "check.h"

class SumStack {
public:
    void push(int value) {
        // TODO: store the value and fold it into the running total
        // >>>
        values.push(value);
        total += value;
        // <<<
    }

    void pop() {
        // TODO: undo exactly what push did, in the other order
        // >>>
        total -= values.top();
        values.pop();
        // <<<
    }

    int top() {
        // TODO: the most recently pushed value
        // >>>
        return values.top();
        // <<<
        // STUB: return -1;
    }

    int sum() {
        // TODO: no loop here, this must be O(1)
        // >>>
        return total;
        // <<<
        // STUB: return -1;
    }

private:
    stack<int> values;
    int total = 0;
};

int main() {
    SumStack st;
    EXPECT_EQ(st.sum(), 0);
    st.push(5);
    st.push(3);
    EXPECT_EQ(st.sum(), 8);
    EXPECT_EQ(st.top(), 3);
    st.pop();
    EXPECT_EQ(st.top(), 5);
    EXPECT_EQ(st.sum(), 5);
    st.push(-2);
    st.push(-2);
    EXPECT_EQ(st.sum(), 1);
    st.pop();
    EXPECT_EQ(st.sum(), 3);
    EXPECT_EQ(st.top(), -2);
    CHECK_REPORT();
}
