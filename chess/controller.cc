#include "controller.h"
#include <string>

void Controller::run() {
    std::string line;
    while (std::cin >> line) {
        if (line != "game") {std::cout << "start a game first: game human human" << std::endl; continue; }
        std::string white, black;
        std::cin >> white >> black; //we only have human human

        board.setup();
        Colour turn = Colour::White;
        bool running = true;
        std::cout << board;
        while (running && std::cin >> line) {
            if (line == "resign") {
                std::cout << (turn == Colour::White ? "Black wins!" : "White wins!") << std::endl;
                (turn == Colour::White ? blackScore : whiteScore) += 1;
                running = false;
                continue;
            }
            if (line != "move") {std::cout << "Invalid command" << std::endl; continue; }

            std::string a, b, promote;
            std::cin >> a >> b;
            while (std::cin.peek() == ' ') std::cin.get();
            if (std::cin.peek() != '\n' && std::cin.peek() != EOF) std::cin >> promote;
            Move want;
            bool moved = false;
            const Piece *p = nullptr;
            if (parsePos(a, want.from) && parsePos(b, want.to)) {
                p = board.get(want.from);
            }
            if (p && p->getColour() == turn) {
                for (Move m : p->pieceMoves(board, want.from)) {
                    if (m.to == want.to && board.isSafe(m, turn)) {
                        if (m.promotion && promote.size() == 1) m.promotion = promote[0];
                        board.movePiece(m);
                        moved = true;
                        break;
                    }
                }
            }
            if (!moved) {std::cout << "Illegal move." << std::endl; continue;}
            turn = opponent(turn);
            std::cout << board;

            if (board.isCheckmate(turn)) {
                std:: cout << (turn == Colour::White ? "Checkmate! Black wins!" : "Checkmate! White wins!") << std::endl;
                (turn == Colour::White ? blackScore : whiteScore) += 1;
                running = false;
            } else if (board.isStalemate(turn)) {
                std::cout << "Stalemate!" << std::endl;
                whiteScore += 0.5;
                blackScore += 0.5;
                running = false;
            } else if (board.isInCheck(turn)) {
                std::cout << (turn == Colour::White ? "White" : "Black") << " is in check." << std::endl;
            }
        }
    }
    std::cout << "Final Score:\nWhite: " << whiteScore << "\nBlack: " << blackScore << std::endl;
}