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

void Board::movePiece(const Move &m) {
    board[m.to.row][m.to.col] = std::move(board[m.from.row][m.from.col]);
    board[m.to.row][m.to.col]->setMoved(true);
    if (m.promotion) {
        char s = m.promotion;
        bool white = board[m.to.row][m.to.col]->getColour() == Colour::White;
        if (white && s >= 'a' && s <= 'z') s = s - 'a' + 'A';
        if (!white && s >= 'A' && s <= 'Z') s = s - 'A' + 'a';
        place(s, m.to);
    }
}

bool Board::isInCheck(Colour c) const {
    Pos king;
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (board[i][j] && board[i][j].get()->symbol() == (c == Colour::White ? 'K' : 'k')) { king = Pos{i, j}; }
        }
    }
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            const Piece *p = board[i][j].get();
            if (!p || p->getColour() == c) continue;
            for (const Move &m : p->pieceMoves(*this, Pos{i, j})) {
                if (m.to == king) return true;
            }
        }
    }
    return false;
}

bool Board::isSafe(const Move &m, Colour c) { // if i were to make a move would my king be in check?
    //temporarily modify the board and then check
    auto temp = std::move(board[m.to.row][m.to.col]);
    board[m.to.row][m.to.col] = std::move(board[m.from.row][m.from.col]);
    bool safe = !isInCheck(c);
    //switch back
    board[m.from.row][m.from.col] = std::move(board[m.to.row][m.to.col]);
    board[m.to.row][m.to.col] = std::move(temp);
    return safe;
}

bool Board::hasLegalMove(Colour c) {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            const Piece *p = board[i][j].get();
            if (!p || p->getColour() != c) continue;
            for (const Move &m : p->pieceMoves(*this, Pos{i, j})) {
                if (isSafe(m, c)) return true; //return true if there is at least 1 legal move
            }
        }
    }
    return false; //after looping through all possible moves
}

bool Board::isCheckmate(Colour c) { return isInCheck(c) && !hasLegalMove(c); }
bool Board::isStalemate(Colour c) { return !isInCheck(c) && !hasLegalMove(c); }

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