#ifndef PIECES_H
#define PIECES_H
#include "piece.h"

class King : public Piece {
    public:
        using Piece::Piece;
        char symbol() const override;
};

class Queen : public Piece {
    public:
        using Piece::Piece;
        char symbol() const override;
};

class Rook : public Piece {
    public:
        using Piece::Piece;
        char symbol() const override;
};

class Bishop : public Piece {
    public:
        using Piece::Piece;
        char symbol() const override;
};

class Knight : public Piece {
    public:
        using Piece::Piece;
        char symbol() const override;
};

class Pawn : public Piece {
    public:
        using Piece::Piece;
        char symbol() const override;
};

#endif