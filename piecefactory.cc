#include "piecefactory.h"
#include "pieces.h"

std::unique_ptr<Piece> createPiece(char symbol) {
    // uppercase means white, lowercase means black
    Colour c = (symbol >= 'A' && symbol <= 'Z') ? Colour::White : Colour::Black;

    // lowercase version, so one switch handles both colours
    char lower = (c == Colour::White) ? symbol-'A'+'a' : symbol;

    switch (lower) {
        case 'k': return std::make_unique<King>(c);
        case 'q': return std::make_unique<Queen>(c);
        case 'r': return std::make_unique<Rook>(c);
        case 'b': return std::make_unique<Bishop>(c);
        case 'n': return std::make_unique<Knight>(c);
        case 'p': return std::make_unique<Pawn>(c);
        default: return nullptr;
    }
}