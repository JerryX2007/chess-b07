#include "piece.h"
#include "board.h"

Piece::Piece(Colour colour) : colour{colour} {}

Colour Piece::getColour() const { return colour; }
bool Piece::hasMoved() const { return moved; }
void Piece::setMoved(bool m) { moved = m; }
void Piece::vision(const Board &b, Pos from, int dr, int dc, int maxSteps, std::vector<Move> &moves) const {
    Pos p{from.row + dr, from.col + dc}; //start 1 step from original pos

    for (int i = 0; i < maxSteps && p.valid(); i++) {
        const Piece *q = b.get(p);
        if (!q) {
            moves.push_back(Move{from, p}); //empty square
        } else {
            if (q->getColour() != getColour()) {
                moves.push_back(Move{from, p}); //capture
            }
            break;
        }
        p.row += dr;
        p.col += dc;
    }
}