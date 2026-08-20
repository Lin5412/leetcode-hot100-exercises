// Exercise 17-2  --  map a phone digit to the letters printed on that key
//
// Keypad:  2 abc   3 def   4 ghi   5 jkl   6 mno   7 pqrs   8 tuv   9 wxyz
//
// TIPS -- two ways, pick whichever reads better to you.
//
// (a) hash map, the general tool for "key -> value":
//       unordered_map<char, string> table = {
//           {'2', "abc"}, {'3', "def"},          // brace-init, one {key, value} per entry
//       };
//       table.at('2')      value for the key, throws std::out_of_range if absent
//       table.count('2')   1 if present, 0 if not
//       table['2']         value, but SILENTLY INSERTS an empty one when absent
//     Put `static const` in front so the table is built once, not on every call.
//
// (b) plain array, because the keys here are exactly '2'..'9':
//       static const string letters[8] = {"abc", "def", ...};
//       letters[digit - '2']       // '2'->0, '3'->1, ... '9'->7
//     Subtracting chars gives their distance: this is the standard C++ idiom
//     for turning a character into an index.

#include "check.h"

// Task: return the letters of one keypad digit.
//   lettersOf('2') -> "abc"
//   lettersOf('7') -> "pqrs"
string lettersOf(char digit) {
    // TODO: return the letter group of this digit
    // >>>
    static const string letters[8] = {"abc", "def", "ghi", "jkl",
                                      "mno", "pqrs", "tuv", "wxyz"};
    return letters[digit - '2'];
    // <<<
    // STUB: return "";
}

int main() {
    EXPECT_EQ(lettersOf('2'), string("abc"));
    EXPECT_EQ(lettersOf('5'), string("jkl"));
    EXPECT_EQ(lettersOf('7'), string("pqrs"));
    EXPECT_EQ(lettersOf('9'), string("wxyz"));
    CHECK_REPORT();
}
