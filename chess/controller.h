#ifndef CONTROLLER_H
#define CONTROLLER_H
#include <iostream>
#include "board.h"

// Reads commands and runs human-vs-human games.
class Controller {
    Board board;
    double whiteScore = 0, blackScore = 0;

    public:
        void run();
};

#endif