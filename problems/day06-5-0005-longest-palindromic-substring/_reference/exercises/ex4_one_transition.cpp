// Exercise 5-4  --  the transition, i.e. where one cell's value comes from
//
// Exercise 3 defined the state: isPal[i][j] means "s[i..j] is a palindrome". This
// exercise answers the second DP question: which ALREADY KNOWN cell does isPal[i][j]
// follow from?
//
// Strip the first and last character off s[i..j] and you are left with
// s[i+1..j-1], a strictly shorter substring, i.e. a cell that a shorter round
// already decided. So:
//
//     s[i] != s[j]        ->  false, the ends do not even match
//     s[i] == s[j] and the piece between them is a palindrome  ->  true
//
// and two lengths have no "piece between them" at all, which is where the base
// cases come from:
//
//     j - i == 0   one char,  always a palindrome
//     j - i == 1   two chars, a palindrome exactly when they are equal
//
// Handle those two before touching innerIsPal, because for them i+1 > j-1 and
// the inner cell is not a real substring. Forgetting this is the single most
// common bug in this problem.
//
// TIPS
//   if (s[i] != s[j]) return false;
//   if (j - i < 2) return true;         // length 1 or 2, and the ends matched
//   return innerIsPal;
//   The parameter innerIsPal stands for the table entry isPal[i+1][j-1]. In
//   exercise 5 you will read it out of the table instead of receiving it.

#include "check.h"

// Task: decide isPal[i][j] from the two end characters and the value of the cell
// just inside it.
//   cellValue("aba", 0, 2, true)  -> true    ends match, "b" inside is a palindrome
//   cellValue("aba", 0, 2, false) -> false   ends match but the inside is not
//   cellValue("aa", 0, 1, false)  -> true    length 2: innerIsPal is meaningless
//   cellValue("ab", 0, 1, true)   -> false   ends differ
bool cellValue(const string& s, int i, int j, bool innerIsPal) {
    // TODO: ends first, then the two short lengths, then the inner cell
    // >>>
    if (s[i] != s[j]) return false;
    if (j - i < 2) return true;
    return innerIsPal;
    // <<<
    // STUB: return false;
}

int main() {
    EXPECT_TRUE(cellValue("a", 0, 0, false));
    EXPECT_TRUE(cellValue("aa", 0, 1, false));
    EXPECT_FALSE(cellValue("ab", 0, 1, true));
    EXPECT_TRUE(cellValue("aba", 0, 2, true));
    EXPECT_FALSE(cellValue("aba", 0, 2, false));
    EXPECT_FALSE(cellValue("abc", 0, 2, true));
    EXPECT_TRUE(cellValue("abba", 0, 3, true));
    EXPECT_FALSE(cellValue("abca", 0, 3, false));
    EXPECT_TRUE(cellValue("babad", 1, 3, true));
    EXPECT_FALSE(cellValue("babad", 0, 4, true));
    CHECK_REPORT();
}
