// 146. LRU Cache
// https://leetcode.com/problems/lru-cache/
//
// This one is a design problem: LeetCode instantiates the class and calls the
// methods, so what you submit is the whole `class LRUCache { ... };` (private
// section included, not the main below).
//
// The members are given to you -- that part is the design, and the README
// explains why it looks like this. What you write are the FIVE bodies marked
// TODO. Run `.\tools\run.ps1 146 solution` when they are done.
//
// The invariant to keep in your head while writing them:
//   * the list runs head <-> most recently used <-> ... <-> least <-> tail
//   * `table` holds exactly one entry per real node, key -> that node
//   * every successful get or put ends with that key's node right behind head

#include "check.h"

class LRUCache {
public:
    LRUCache(int capacity) {
        // TODO: store the capacity and wire the two sentinels to each other
        // >>>
        cap = capacity;
        head = new Node(0, 0);
        tail = new Node(0, 0);
        head->next = tail;
        tail->prev = head;
        // <<<
        // STUB: cap = capacity; head = nullptr; tail = nullptr;
    }

    int get(int key) {
        // TODO: absent -> -1; present -> move its node to the front, return value
        // >>>
        auto it = table.find(key);
        if (it == table.end()) return -1;
        Node* node = it->second;
        detach(node);
        pushFront(node);
        return node->value;
        // <<<
        // STUB: return -2;
    }

    void put(int key, int value) {
        // TODO: present -> overwrite and move to the front; absent -> insert a
        // new node at the front, then evict tail->prev if the size went over cap
        // >>>
        auto it = table.find(key);
        if (it != table.end()) {
            Node* node = it->second;
            node->value = value;
            detach(node);
            pushFront(node);
            return;
        }
        Node* node = new Node(key, value);
        table[key] = node;
        pushFront(node);
        if ((int)table.size() > cap) {
            Node* lru = tail->prev;
            detach(lru);
            table.erase(lru->key);
            delete lru;
        }
        // <<<
        // STUB: return;
    }

private:
    struct Node {
        int key;
        int value;
        Node* prev;
        Node* next;
        Node(int k, int v) : key(k), value(v), prev(nullptr), next(nullptr) {}
    };

    int cap;
    Node* head;
    Node* tail;
    unordered_map<int, Node*> table;

    void detach(Node* node) {
        // TODO: exercise 1, task 1
        // >>>
        node->prev->next = node->next;
        node->next->prev = node->prev;
        // <<<
        // STUB: return;
    }

    void pushFront(Node* node) {
        // TODO: exercise 1, task 2, with `head` taken from the member instead of a
        // parameter
        // >>>
        node->next = head->next;
        node->prev = head;
        head->next->prev = node;
        head->next = node;
        // <<<
        // STUB: return;
    }
};

int main() {
    // the example from the statement
    LRUCache one(2);
    one.put(1, 1);
    one.put(2, 2);
    EXPECT_EQ(one.get(1), 1);
    one.put(3, 3);
    EXPECT_EQ(one.get(2), -1);
    one.put(4, 4);
    EXPECT_EQ(one.get(1), -1);
    EXPECT_EQ(one.get(3), 3);
    EXPECT_EQ(one.get(4), 4);

    // capacity 1: every put evicts the previous key
    LRUCache two(1);
    two.put(2, 1);
    EXPECT_EQ(two.get(2), 1);
    two.put(3, 2);
    EXPECT_EQ(two.get(2), -1);
    EXPECT_EQ(two.get(3), 2);

    // put on an existing key overwrites AND counts as a use
    LRUCache three(2);
    three.put(1, 1);
    three.put(2, 2);
    three.put(1, 10);
    three.put(3, 3);
    EXPECT_EQ(three.get(1), 10);
    EXPECT_EQ(three.get(2), -1);
    EXPECT_EQ(three.get(3), 3);

    // get also counts as a use
    LRUCache four(2);
    four.put(1, 1);
    four.put(2, 2);
    EXPECT_EQ(four.get(1), 1);
    four.put(3, 3);
    EXPECT_EQ(four.get(1), 1);
    EXPECT_EQ(four.get(2), -1);

    CHECK_REPORT();
}
