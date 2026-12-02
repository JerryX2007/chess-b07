#include "pieces.h"
#include "board.h"

char King::symbol() const {
    return getColour() == Colour::White ? 'K' : 'k';
}

std::vector<Move> King::pieceMoves(const Board &b, Pos from) const {
    std::vector<Move> moves;
    vision(b, from,  1,  0, 1, moves);   // up
    vision(b, from, -1,  0, 1, moves);   // down
    vision(b, from,  0,  1, 1, moves);   // right
    vision(b, from,  0, -1, 1, moves);   // left
    vision(b, from,  1,  1, 1, moves);   // up-right
    vision(b, from,  1, -1, 1, moves);   // up-left
    vision(b, from, -1,  1, 1, moves);   // down-right
    vision(b, from, -1, -1, 1, moves);   // down-left
    return moves;
}

char Queen::symbol() const {
    return getColour() == Colour::White ? 'Q' : 'q';
}

std::vector<Move> Queen::pieceMoves(const Board &b, Pos from) const {
    std::vector<Move> moves;
    vision(b, from,  1,  0, 7, moves);   // up
    vision(b, from, -1,  0, 7, moves);   // down
    vision(b, from,  0,  1, 7, moves);   // right
    vision(b, from,  0, -1, 7, moves);   // left
    vision(b, from,  1,  1, 7, moves);   // up-right
    vision(b, from,  1, -1, 7, moves);   // up-left
    vision(b, from, -1,  1, 7, moves);   // down-right
    vision(b, from, -1, -1, 7, moves);   // down-left
    return moves;
}

char Bishop::symbol() const {
    return getColour() == Colour::White ? 'B' : 'b';
}

std::vector<Move> Bishop::pieceMoves(const Board &b, Pos from) const {
    std::vector<Move> moves;
    vision(b, from,  1,  1, 7, moves);   // up-right
    vision(b, from,  1, -1, 7, moves);   // up-left
    vision(b, from, -1,  1, 7, moves);   // down-right
    vision(b, from, -1, -1, 7, moves);   // down-left
    return moves;
}

char Knight::symbol() const {
    return getColour() == Colour::White ? 'N' : 'n';
}

std::vector<Move> Knight::pieceMoves(const Board &b, Pos from) const {
    std::vector<Move> moves;
    //Only moves in L shape (hop)
    vision(b, from,  1,  2, 1, moves);
    vision(b, from,  2,  1, 1, moves);
    vision(b, from,  2, -1, 1, moves);
    vision(b, from,  1, -2, 1, moves);
    vision(b, from, -1, -2, 1, moves);
    vision(b, from, -2, -1, 1, moves);
    vision(b, from, -2,  1, 1, moves);
    vision(b, from, -1,  2, 1, moves);
    return moves;
}

char Pawn::symbol() const {
    return getColour() == Colour::White ? 'P' : 'p';
}

std::vector<Move> Pawn::pieceMoves(const Board &b, Pos from) const {
    std::vector<Move> moves;
    int direction;
    if (getColour() == Colour::White) {
        direction = 1;
    } else {
        direction = -1;
    }

    int promotionRow = (direction == 1) ? 7 : 0;

    Pos forward{from.row + direction, from.col};
    if (forward.valid() && !b.get(forward)) {
        moves.push_back(Move{from, forward});
        Pos doubleForward{from.row + 2 * direction, from.col};
        if (doubleForward.valid() && !b.get(doubleForward) && !hasMoved()) {
            moves.push_back(Move{from, doubleForward});
        }
    }

    //Captures are diagonal
    // so go 1 in direction (dc) and +- 1 dr
    for (int dr : {-1, 1}) {
        Pos cap{from.row + direction, from.col + dr};
        if (cap.valid() && b.get(cap)) {
            const Piece *p = b.get(cap);
            if (p->getColour() != getColour()) { moves.push_back(Move{from, cap}); }
        }
    }

    for (Move &m : moves) {
        if (m.to.row == promotionRow) m.promotion = 'Q';
    }
    return moves;
}

char Rook::symbol() const {
    return getColour() == Colour::White ? 'R' : 'r';
}

std::vector<Move> Rook::pieceMoves(const Board &b, Pos from) const {
    std::vector<Move> moves;
    vision(b, from,  1,  0, 7, moves);   // up
    vision(b, from, -1,  0, 7, moves);   // down
    vision(b, from,  0,  1, 7, moves);   // right
    vision(b, from,  0, -1, 7, moves);   // left
    return moves;
}