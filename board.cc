#include "board.h"
#include "piecefactory.h"
#include <string>
#include <utility>
#include <iostream>

const Piece *Board::get(Pos p) const {
    if (!p.valid()) return nullptr;
    return board[p.row][p.col].get();
}

bool Board::place(char symbol, Pos p) {
    auto n = createPiece(symbol);
    if (n != nullptr && p.valid()) {
        board[p.row][p.col] = std::move(n);
        return true;
    }
    return false;
}

void Board::remove(Pos p) {
    if (p.valid()) {
        board[p.row][p.col] = nullptr;
    }
}

void Board::clear() {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            board[i][j] = nullptr;
        }
    }
}

void Board::setup() {
    Board::clear();
    for (int i = 0; i < 8; i++) {
        board[1][i] = createPiece('P');
        board[6][i] = createPiece('p');
    }
    board[0][0] = createPiece('R');
    board[0][1] = createPiece('N');
    board[0][2] = createPiece('B');
    board[0][3] = createPiece('Q');
    board[0][4] = createPiece('K');
    board[0][5] = createPiece('B');
    board[0][6] = createPiece('N');
    board[0][7] = createPiece('R');

    board[7][0] = createPiece('r');
    board[7][1] = createPiece('n');
    board[7][2] = createPiece('b');
    board[7][3] = createPiece('q');
    board[7][4] = createPiece('k');
    board[7][5] = createPiece('b');
    board[7][6] = createPiece('n');
    board[7][7] = createPiece('r');
}

std::ostream &operator<<(std::ostream &out, const Board &b) {
    for (int row = 7; row >= 0; --row) {           // rank 8 at the top
        out << row + 1 << ' ';
        for (int col = 0; col < 8; ++col) {
            const Piece *p = b.get(Pos{row, col});
            if (p) out << p->symbol();
            else out << ((row + col) % 2 == 0 ? '_' : ' ');
        }
        out << '\n';
    }
    out << "\n  abcdefgh" << std::endl;
    return out;
}