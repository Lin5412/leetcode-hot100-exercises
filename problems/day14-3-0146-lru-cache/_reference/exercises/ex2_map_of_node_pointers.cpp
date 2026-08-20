// Exercise 146-2  --  a hash map whose values are node pointers
//
// The doubly linked list of exercise 1 keeps the recency order, but finding a key
// in it would cost O(n). So the cache keeps a second structure alongside it:
// a hash map from key to the ADDRESS of that key's node. Looking a key up is
// then one hash probe, and the node it hands back is the very node sitting in
// the list, ready to be detached and re-inserted.
//
// Nothing is duplicated. `unordered_map<int, Node*>` stores pointers; the nodes
// themselves exist once, on the heap, linked into the list.
//
// TIPS
//   unordered_map<int, Node*> table;
//   table[key] = node;            insert or overwrite. Only on a NON-const map.
//   auto it = table.find(key);
//   if (it == table.end()) { ... }        key is absent
//   it->second                    the Node* stored under that key
//   it->second->value             ... and the value inside that node
//   table.at(key)                 the only subscript-like lookup allowed on a
//                                 CONST map; throws if the key is absent
//   table.erase(key);             remove the entry. It does NOT delete the node
//                                 the pointer pointed at -- that is your job.
//   table.count(key)              1 if present, 0 if not
//   (int)table.size()             cast it before comparing against an int, or
//                                 -Wall complains about signed vs unsigned
//
// `table` below is passed as `const unordered_map<...>&`, so `table[key]` will
// not compile: operator[] inserts a default entry when the key is missing, and
// inserting into a const map is not allowed. Use find or at.

#include "check.h"

struct Node {
    int key;
    int value;
    Node* prev;
    Node* next;
    Node(int k, int v) : key(k), value(v), prev(nullptr), next(nullptr) {}
};

// Task 1: for every key, the value stored in its node, or -1 if the key is not
// in the map.
//   keys [1, 2, 5] against a map holding 1 -> 100 and 5 -> 500
//     gives [100, -1, 500]
vector<int> lookupAll(const unordered_map<int, Node*>& table,
                      const vector<int>& keys) {
    // TODO: one find per key
    // >>>
    vector<int> res;
    for (int key : keys) {
        auto it = table.find(key);
        if (it == table.end()) {
            res.push_back(-1);
        } else {
            res.push_back(it->second->value);
        }
    }
    return res;
    // <<<
    // STUB: return {};
}

// Task 2: drop the entry for `key` and delete the node it pointed at. Doing
// nothing when the key is absent.
void dropKey(unordered_map<int, Node*>& table, int key) {
    // TODO: find it, delete the node, erase the entry
    // >>>
    auto it = table.find(key);
    if (it == table.end()) return;
    delete it->second;
    table.erase(key);
    // <<<
    // STUB: return;
}

int main() {
    unordered_map<int, Node*> table;
    table[1] = new Node(1, 100);
    table[5] = new Node(5, 500);
    table[9] = new Node(9, 900);

    vector<int> keys = {1, 2, 5, 9};
    EXPECT_EQ(lookupAll(table, keys), vector<int>({100, -1, 500, 900}));
    EXPECT_EQ((int)table.size(), 3);

    dropKey(table, 5);
    EXPECT_EQ((int)table.size(), 2);
    EXPECT_EQ((int)table.count(5), 0);
    EXPECT_EQ((int)table.count(9), 1);

    dropKey(table, 4);
    EXPECT_EQ((int)table.size(), 2);

    vector<int> keys2 = {9, 5};
    EXPECT_EQ(lookupAll(table, keys2), vector<int>({900, -1}));

    CHECK_REPORT();
}
