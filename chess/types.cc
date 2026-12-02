#include "types.h"

bool parsePos(const std::string &s, Pos &p) {
    if (s.size() != 2) return false; // move (a-h)(1-8) should not exceed 2 characters
    if (s[0] > 'h' || s[0] < 'a' || s[1] > '8' || s[1] < '1') return false; // should be within (a-h)(1-8)
    p.row = s[1] - '1';
    p.col = s[0] - 'a';
    return true;

}