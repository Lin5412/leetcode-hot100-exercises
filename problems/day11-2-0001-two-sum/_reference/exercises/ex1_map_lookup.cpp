// Exercise 1-1  --  unordered_map: put a key in, get a value out
//
// You know what a hash table is from CS225. This exercise is purely about the STL
// spelling of it. `unordered_map<K, V>` is the hash table; `map<K, V>` is the
// red-black tree with sorted keys and an extra log n. Unless you need the keys
// in order, use unordered_map.
//
// TIPS -- every line you need, verbatim
//   unordered_map<string, int> m;      empty map: key type first, value type second
//   m["apple"] = 3;                    insert, or overwrite if the key is there
//   m.count("apple")                   1 if the key is present, 0 if not
//   m.at("apple")                      the value; THROWS std::out_of_range if absent
//   m["pear"]                          the value too, BUT if "pear" is absent this
//                                      SILENTLY INSERTS it with a value-initialised
//                                      value (0 for int) and the map grows
//   auto it = m.find("apple");         iterator to the entry, or m.end() if absent
//   if (it != m.end()) { it->second }  it->first is the key, it->second is the value
//   m.size()                           number of keys (size_t, cast it to int to return)
//   m.erase("apple");                  remove a key
//
// So: to ASK whether a key exists, use count() or find(). Never use [] for a
// question -- [] is a statement, and on a missing key it changes the map.
//
// (On a `const unordered_map` [] does not even compile: at() is the only reader.
// That is the same rule seen from the other side.)

#include "check.h"

// Task 1: keys[i] maps to vals[i]. Build the map, then return the value stored
// under q, or -1 if q is not a key. The two vectors have the same length and no
// key repeats.
//   lookup({"apple", "pear"}, {3, 7}, "pear") -> 7
//   lookup({"apple", "pear"}, {3, 7}, "fig")  -> -1
int lookup(const vector<string>& keys, const vector<int>& vals, const string& q) {
    // TODO: build the map, then answer with count()/at() (or find())
    // >>>
    unordered_map<string, int> m;
    for (int i = 0; i < (int)keys.size(); ++i) {
        m[keys[i]] = vals[i];
    }
    if (m.count(q) == 0) return -1;
    return m.at(q);
    // <<<
    // STUB: return 0;
}

// Task 2: demonstrate the trap above. Build a map that stores 1 under every key
// of `keys`, then read the value of q WITH THE [] OPERATOR -- write these two
// lines, where the second only silences the unused-variable warning:
//     int probed = m[q];
//     (void)probed;
// and finally return m.size().
// The whole point is that the size you report depends on whether q was present.
//   sizeAfterBracketRead({"a", "b"}, "a") -> 2   (nothing inserted)
//   sizeAfterBracketRead({"a", "b"}, "c") -> 3   ("c" got silently inserted)
int sizeAfterBracketRead(const vector<string>& keys, const string& q) {
    // TODO: build with m[k] = 1, then read m[q], then return the size
    // >>>
    unordered_map<string, int> m;
    for (const string& k : keys) {
        m[k] = 1;
    }
    int probed = m[q];
    (void)probed;
    return (int)m.size();
    // <<<
    // STUB: return 0;
}

int main() {
    vector<string> keys = {"apple", "pear", "plum"};
    vector<int> vals = {3, 7, 5};
    EXPECT_EQ(lookup(keys, vals, "pear"), 7);
    EXPECT_EQ(lookup(keys, vals, "apple"), 3);
    EXPECT_EQ(lookup(keys, vals, "plum"), 5);
    EXPECT_EQ(lookup(keys, vals, "fig"), -1);

    vector<string> ab = {"a", "b"};
    EXPECT_EQ(sizeAfterBracketRead(ab, "c"), 3);
    EXPECT_EQ(sizeAfterBracketRead(ab, "a"), 2);
    CHECK_REPORT();
}
