// Exercise 49-2  --  bucketing items under a key, then collecting the buckets
//
// The container is `unordered_map<string, vector<string>>`: one key, a whole
// vector of items behind it. Here operator[]'s silent insertion is exactly what
// you want -- the first item of a new key finds a fresh empty vector waiting.
//
// TIPS
//   unordered_map<string, vector<string>> groups;
//   groups[key].push_back(item);       creates an empty vector<string> for an
//                                      unseen key, then appends to it. One line,
//                                      no "does this key exist yet" test needed
//
//   vector<vector<string>> out;
//   for (auto& kv : groups) {
//       out.push_back(kv.second);      kv.second IS the vector<string>; push_back
//   }                                  copies it into out
//   for (auto& [k, v] : groups) { out.push_back(v); }    same thing, C++17 spelling
//
// The order in which the walk hands you the buckets is arbitrary, and so is the
// order of the groups you return. Inside one bucket, however, the items stay in
// the order you pushed them.

#include "check.h"

// Task: items[i] belongs to the group named keys[i] (same length, keys repeat).
// Return every group. The order of the groups does not matter.
//   groupByKey({"eat", "tea", "bat"}, {"aet", "aet", "abt"})
//       -> {{"eat", "tea"}, {"bat"}}          (in some order)
vector<vector<string>> groupByKey(const vector<string>& items,
                                  const vector<string>& keys) {
    // TODO: bucket everything into a map, then move the buckets into a vector
    // >>>
    unordered_map<string, vector<string>> groups;
    for (int i = 0; i < (int)items.size(); ++i) {
        groups[keys[i]].push_back(items[i]);
    }
    vector<vector<string>> out;
    for (auto& kv : groups) {
        out.push_back(kv.second);
    }
    return out;
    // <<<
    // STUB: return {};
}

// Sorts inside each group so the checks below do not depend on any ordering.
static vector<vector<string>> normalized(vector<vector<string>> g) {
    for (auto& one : g) sort(one.begin(), one.end());
    return g;
}

int main() {
    vector<string> items = {"eat", "tea", "tan", "ate", "nat", "bat"};
    vector<string> keys = {"aet", "aet", "ant", "aet", "ant", "abt"};
    EXPECT_SET_EQ(normalized(groupByKey(items, keys)),
                  vector<vector<string>>({{"ate", "eat", "tea"},
                                          {"nat", "tan"},
                                          {"bat"}}));

    vector<string> one = {"x"};
    vector<string> onekey = {"x"};
    EXPECT_SET_EQ(normalized(groupByKey(one, onekey)),
                  vector<vector<string>>({{"x"}}));

    vector<string> none;
    EXPECT_SET_EQ(normalized(groupByKey(none, none)), vector<vector<string>>({}));
    CHECK_REPORT();
}
