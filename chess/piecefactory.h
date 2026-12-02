#ifndef PIECEFACTORY_H
#define PIECEFACTORY_H
#include <memory>
#include "piece.h"

// Creates a piece from its symbol (uppercase is white, lowercase is black).
std::unique_ptr<Piece> createPiece(char symbol);

#endif