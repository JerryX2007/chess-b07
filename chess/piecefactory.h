#ifndef PIECEFACTORY_H
#define PIECEFACTORY_H
#include <memory>
#include "piece.h"

// Creates a piece from its symbol ('K' = white king, 'q' = black queen).
std::unique_ptr<Piece> createPiece(char symbol);

#endif