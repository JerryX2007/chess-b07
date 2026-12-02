#ifndef PIECE_H
#define PIECE_H
#include "types.h"
#include <vector>
#include "board.h"

class Piece {
    Colour colour;
    bool moved = false;

    public:
        explicit Piece(Colour colour);   // explicit: no accidental conversion from Colour
        virtual ~Piece() = default;

        Colour getColour() const;
        bool hasMoved() const;
        void setMoved(bool m);

    virtual char symbol() const = 0; // solely virtual
    virtual std::vector<Move> candidateMoves(const Board &b, Pos from) const = 0; // solely virtual

    protected:
        void vision(const Board &b, Pos from, int dr, int dc, int maxSteps, std::vector<Move> &out) const;
};

#endif