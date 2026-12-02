#ifndef PIECES_H
#define PIECES_H
#include "piece.h"
#include "board.h"

class King : public Piece {
    public:
        using Piece::Piece;
        char symbol() const override;
        std::vector<Move> pieceMoves(const Board &b, Pos from) const override;
};

class Queen : public Piece {
    public:
        using Piece::Piece;
        char symbol() const override;
        std::vector<Move> pieceMoves(const Board &b, Pos from) const override;
};

class Rook : public Piece {
    public:
        using Piece::Piece;
        char symbol() const override;
        std::vector<Move> pieceMoves(const Board &b, Pos from) const override;
};

class Bishop : public Piece {
    public:
        using Piece::Piece;
        char symbol() const override;
        std::vector<Move> pieceMoves(const Board &b, Pos from) const override;
};

class Knight : public Piece {
    public:
        using Piece::Piece;
        char symbol() const override;
        std::vector<Move> pieceMoves(const Board &b, Pos from) const override;
};

class Pawn : public Piece {
    public:
        using Piece::Piece;
        char symbol() const override;
        std::vector<Move> pieceMoves(const Board &b, Pos from) const override;
};

#endif