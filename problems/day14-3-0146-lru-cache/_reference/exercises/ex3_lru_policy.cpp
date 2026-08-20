// Exercise 146-3  --  the eviction policy, with no pointers in sight
//
// Before wiring anything together, get the rule itself exactly right. Here the
// recency order is just a vector of keys, most recently used at the FRONT.
// Using a key means:
//
//   * if the key is already in the vector, remove it from where it is;
//   * put it at the front;
//   * if the vector is now longer than `capacity`, drop the last element.
//
// That last element is the least recently used key -- the one a real cache
// would evict. Note that touching a key that is ALREADY present must still move
// it to the front: in the real problem, `put` on an existing key counts as a
// use, which is the single most commonly missed rule of this exercise.
//
// A vector makes every step O(n), which is why the real solution uses a linked
// list instead. The policy is identical.
//
// TIPS
//   vector<int> order;
//   order.insert(order.begin(), key);       insert at the front
//   order.erase(order.begin() + i);         erase the element at index i
//   order.pop_back();                       drop the last element
//   for (int i = 0; i < (int)order.size(); ++i) { ... }
//                                           scan for the key's index; the cast
//                                           keeps -Wall quiet
//   order.size(), order.empty()
//
// Do not name your loop variable or your index `find` or `count`; both names
// already exist in namespace std and the resulting error message will not
// mention the real problem.

#include "check.h"

// Task: run the key sequence through a cache of the given capacity and return
// the final contents, most recently used first.
//   capacity 2, keys [1, 2, 1, 3]  ->  [3, 1]
vector<int> touchOrder(int capacity, const vector<int>& keys) {
    // TODO: for each key -- remove if present, push to the front, evict if over
    // >>>
    vector<int> order;
    for (int key : keys) {
        for (int i = 0; i < (int)order.size(); ++i) {
            if (order[i] == key) {
                order.erase(order.begin() + i);
                break;
            }
        }
        order.insert(order.begin(), key);
        if ((int)order.size() > capacity) order.pop_back();
    }
    return order;
    // <<<
    // STUB: return {};
}

int main() {
    vector<int> k1 = {1, 2, 1, 3, 2, 4};
    EXPECT_EQ(touchOrder(2, k1), vector<int>({4, 2}));

    vector<int> k2 = {1, 2, 1, 3};
    EXPECT_EQ(touchOrder(2, k2), vector<int>({3, 1}));

    vector<int> k3 = {1, 2, 3};
    EXPECT_EQ(touchOrder(1, k3), vector<int>({3}));

    vector<int> k4 = {1, 1, 1};
    EXPECT_EQ(touchOrder(3, k4), vector<int>({1}));

    vector<int> k5 = {1, 2, 3, 4};
    EXPECT_EQ(touchOrder(5, k5), vector<int>({4, 3, 2, 1}));

    vector<int> k6 = {};
    EXPECT_EQ(touchOrder(2, k6), vector<int>({}));

    CHECK_REPORT();
}
