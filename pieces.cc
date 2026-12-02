#include "pieces.h"

char King::symbol() const {
    return getColour() == Colour::White ? 'K' : 'k';
}

char Queen::symbol() const {
    return getColour() == Colour::White ? 'Q' : 'q';
}

char Bishop::symbol() const {
    return getColour() == Colour::White ? 'B' : 'b';
}

char Knight::symbol() const {
    return getColour() == Colour::White ? 'N' : 'n';
}

char Pawn::symbol() const {
    return getColour() == Colour::White ? 'P' : 'p';
}

char Rook::symbol() const {
    return getColour() == Colour::White ? 'R' : 'r';
}