#pragma once
#include "board.h"
#include "types.h"
#include <vector>

std::vector<Move> GetLegalMoves(const Board& board, const Square& square);

void AddSlidingMoves(const Board& board, const Square& square, int file_dir, int rank_dir, std::vector<Move>& moves);