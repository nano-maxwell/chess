#include "board.h"
#include "move_generator.h"
#include "types.h"
#include <cmath>
#include <vector>

std::vector<Move> GetLegalMoves(const Board& board, const Square& square) {
    std::optional<Piece> piece = board.GetPiece(square);
    
    if (!piece.has_value()) {
        return {};
    }
    
    std::vector<Move> moves;

    switch (piece.value().type) {
        case PieceType::Pawn: {
            int direction = (piece.value().color == Color::White) ? 1 : -1;
            int start_rank = (piece.value().color == Color::White) ? 1 : 6;

            if (Square{square.file, square.rank + direction}.IsValid() && !board.GetPiece(Square{square.file, square.rank + direction}).has_value()) {
                moves.emplace_back(Move{square, Square{square.file, square.rank + direction}});

                if (square.rank == start_rank && !board.GetPiece(Square{square.file, square.rank + 2 * direction}).has_value()) {
                    moves.emplace_back(Move{square, Square{square.file, square.rank + 2 * direction}});
                }
            }
            
            if (square.file < 7) {
                auto target = board.GetPiece(Square{square.file + 1, square.rank + direction});
                if (target.has_value() && target.value().color != piece.value().color) {
                    moves.emplace_back(Move{square, Square{square.file + 1, square.rank + direction}});
                }
            }

            if (square.file > 0) {
                auto target = board.GetPiece(Square{square.file - 1, square.rank + direction});
                if (target.has_value() && target.value().color != piece.value().color) {
                    moves.emplace_back(Move{square, Square{square.file - 1, square.rank + direction}});
                }
            }
            break;
        }
        case PieceType::Bishop: {
            AddSlidingMoves(board, square, 1, 1, moves);
            AddSlidingMoves(board, square, 1, -1, moves);
            AddSlidingMoves(board, square, -1, 1, moves);
            AddSlidingMoves(board, square, -1, -1, moves);
            break;
        }
        case PieceType::Knight: {
            int dirs[4] = {2, 1, -1, -2};

            for (int i : dirs) {
                for (int j : dirs) {
                    if (abs(i) != abs(j) && Square{square.file + i, square.rank + j}.IsValid() && (!board.GetPiece(Square{square.file + i, square.rank + j}).has_value() || board.GetPiece(Square{square.file + i, square.rank + j}).value().color != piece.value().color)) {
                        moves.emplace_back(Move{square, Square{square.file + i, square.rank + j}});
                    }
                }
            }
            break;
        }
        case PieceType::Rook: {
            AddSlidingMoves(board, square, 1, 0, moves);
            AddSlidingMoves(board, square, -1, 0, moves);
            AddSlidingMoves(board, square, 0, 1, moves);
            AddSlidingMoves(board, square, 0, -1, moves);
            break;
        }
        case PieceType::Queen: {
            AddSlidingMoves(board, square, 1, 0, moves);
            AddSlidingMoves(board, square, -1, 0, moves);
            AddSlidingMoves(board, square, 0, 1, moves);
            AddSlidingMoves(board, square, 0, -1, moves);
            AddSlidingMoves(board, square, 1, 1, moves);
            AddSlidingMoves(board, square, 1, -1, moves);
            AddSlidingMoves(board, square, -1, 1, moves);
            AddSlidingMoves(board, square, -1, -1, moves);
            break;
        }
        case PieceType::King: {
            int dirs[3] = {1, -1, 0};

            for (int i : dirs) {
                for (int j : dirs) {
                    if (!(i == 0 && j == 0) && Square{square.file + i, square.rank + j}.IsValid() && (!board.GetPiece(Square{square.file + i, square.rank + j}).has_value() || board.GetPiece(Square{square.file + i, square.rank + j}).value().color != piece.value().color)) {
                        moves.emplace_back(Move{square, Square{square.file + i, square.rank + j}});
                    }
                }
            }
            break;
        }
    }
    
    return moves;
}

void AddSlidingMoves(const Board& board, const Square& square, int file_dir, int rank_dir, std::vector<Move>& moves) {
    std::optional<Piece> piece = board.GetPiece(square);
    
    if (!piece.has_value()) {
        return;
    }

    int file = square.file + file_dir;
    int rank = square.rank + rank_dir;
    Square curr{file, rank};

    while (curr.IsValid()) {
        if (!board.GetPiece(curr).has_value()) {
            moves.emplace_back(Move{square, curr});
        } else {
            if (board.GetPiece(curr).value().color != piece.value().color) {
                moves.emplace_back(Move{square, curr});
            }
            return;
        }

        curr.file += file_dir;
        curr.rank += rank_dir;
    }
}