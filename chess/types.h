#ifndef TYPES_H
#define TYPES_H
#include <string>

enum class Colour { White, Black };

inline Colour opponent(Colour c) {
    if (c == Colour::White) return Colour::Black;
    else {
        return Colour::White;
    }
}

struct Pos {
    int row = -1, col = -1;
    bool valid() const {
        if (row >= 0 && row <= 7 && col >= 0 && col <= 7) {
            return true;
        }
        return false;
    }

    bool operator==(const Pos &) const = default;
};

struct Move {
    Pos from, to;
    char promotion = '\0';
};

bool parsePos(const std::string &s, Pos &p);
#endif