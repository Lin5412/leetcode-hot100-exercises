// Exercise 394-1  --  reading multi-digit numbers out of a string
//
// "10[a]" has a two-digit repeat count, so a digit character is never a whole
// number by itself. The standard accumulation is
//
//     k = k * 10 + (c - '0');
//
// applied while the digits keep coming, and the number is finished (and k reset
// to 0) as soon as a non-digit shows up. Do not forget a number that ends at the
// end of the string.
//
// TIPS
//   isdigit(c)                     true for '0'..'9'  (from <cctype>)
//   k = k * 10 + (c - '0');        one more digit onto the number being read
//   bool reading = false;          "am I in the middle of a number right now"
//   res.push_back(k);              store a finished number
//   for (char c : s) { ... }       range-for over a string

#include "check.h"

// Task: every number appearing in s, left to right.
//   numbersIn("3[a2[c]]")   -> [3, 2]
//   numbersIn("12[ab]300[c]") -> [12, 300]
//   numbersIn("abc")        -> []
//   numbersIn("7")          -> [7]
vector<int> numbersIn(const string& s) {
    // TODO: accumulate while the digits last, flush when they stop
    // >>>
    vector<int> res;
    int k = 0;
    bool reading = false;
    for (char c : s) {
        if (isdigit(c)) {
            k = k * 10 + (c - '0');
            reading = true;
        } else if (reading) {
            res.push_back(k);
            k = 0;
            reading = false;
        }
    }
    if (reading) res.push_back(k);
    return res;
    // <<<
    // STUB: return {};
}

int main() {
    EXPECT_EQ(numbersIn("3[a2[c]]"), vector<int>({3, 2}));
    EXPECT_EQ(numbersIn("12[ab]300[c]"), vector<int>({12, 300}));
    EXPECT_EQ(numbersIn("7"), vector<int>({7}));
    EXPECT_EQ(numbersIn("a10"), vector<int>({10}));
    EXPECT_EQ(numbersIn("2[abc]3[cd]ef"), vector<int>({2, 3}));
    EXPECT_EQ(numbersIn("abc"), vector<int>({}));
    CHECK_REPORT();
}
