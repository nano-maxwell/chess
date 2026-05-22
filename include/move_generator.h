#ifndef CHESS_MOVE_GENERATOR_H_
#define CHESS_MOVE_GENERATOR_H_

#include "board.h"
#include "types.h"
#include <vector>

std::vector<Move> GetLegalMoves(const Board& board, const Square& square);

bool IsInCheck(const Board& board, Color color);

bool ContainsDestination(const Square& square, const std::vector<Move>& moves);

#endif