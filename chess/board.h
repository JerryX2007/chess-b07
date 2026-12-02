#ifndef BOARD_H
#define BOARD_H
#include <memory>
#include <iostream>
#include "piece.h"
#include "types.h"

// Stores the pieces on an 8x8 grid
class Board {
    std::unique_ptr<Piece> board[8][8]; 

    public:
        Board() = default;
        Board(const Board &) = delete;
        Board &operator=(const Board &) = delete;

        const Piece *get(Pos p) const;
        bool place(char symbol, Pos p);
        void remove(Pos p);
        void clear();
        void setup();
    
};
std::ostream &operator<<(std::ostream &out, const Board &b);

#endif