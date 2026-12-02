#include <iostream>
#include "board.h"

int main() {
    Board board;
    board.setup();
    std::cout << board;
}