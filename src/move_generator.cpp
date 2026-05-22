#include "board.h"
#include "move_generator.h"
#include "types.h"
#include <cmath>
#include <vector>

void AddSlidingMoves(const Board& board, const Square& square, int file_dir, int rank_dir, std::vector<Move>& moves);

std::vector<Move> GetLegalMoves(const Board& board, const Square& selected_square) {
    std::optional<Piece> piece = board.GetPiece(selected_square);
    
    if (!piece.has_value()) {
        return {};
    }
    
    std::vector<Move> moves;

    switch (piece.value().type) {
        case PieceType::Pawn: {
            int direction = (piece.value().color == Color::White) ? 1 : -1;
            int start_rank = (piece.value().color == Color::White) ? 1 : 6;

            if (Square{selected_square.file, selected_square.rank + direction}.IsValid() && !board.GetPiece(Square{selected_square.file, selected_square.rank + direction}).has_value()) {
                moves.emplace_back(Move{selected_square, Square{selected_square.file, selected_square.rank + direction}});

                if (selected_square.rank == start_rank && !board.GetPiece(Square{selected_square.file, selected_square.rank + 2 * direction}).has_value()) {
                    moves.emplace_back(Move{selected_square, Square{selected_square.file, selected_square.rank + 2 * direction}});
                }
            }
            
            if (selected_square.file < 7) {
                auto target = board.GetPiece(Square{selected_square.file + 1, selected_square.rank + direction});
                if (target.has_value() && target.value().color != piece.value().color) {
                    moves.emplace_back(Move{selected_square, Square{selected_square.file + 1, selected_square.rank + direction}});
                }
            }

            if (selected_square.file > 0) {
                auto target = board.GetPiece(Square{selected_square.file - 1, selected_square.rank + direction});
                if (target.has_value() && target.value().color != piece.value().color) {
                    moves.emplace_back(Move{selected_square, Square{selected_square.file - 1, selected_square.rank + direction}});
                }
            }
            break;
        }
        case PieceType::Bishop: {
            AddSlidingMoves(board, selected_square, 1, 1, moves);
            AddSlidingMoves(board, selected_square, 1, -1, moves);
            AddSlidingMoves(board, selected_square, -1, 1, moves);
            AddSlidingMoves(board, selected_square, -1, -1, moves);
            break;
        }
        case PieceType::Knight: {
            int dirs[4] = {2, 1, -1, -2};

            for (int i : dirs) {
                for (int j : dirs) {
                    if (abs(i) != abs(j) && Square{selected_square.file + i, selected_square.rank + j}.IsValid() && (!board.GetPiece(Square{selected_square.file + i, selected_square.rank + j}).has_value() || board.GetPiece(Square{selected_square.file + i, selected_square.rank + j}).value().color != piece.value().color)) {
                        moves.emplace_back(Move{selected_square, Square{selected_square.file + i, selected_square.rank + j}});
                    }
                }
            }
            break;
        }
        case PieceType::Rook: {
            AddSlidingMoves(board, selected_square, 1, 0, moves);
            AddSlidingMoves(board, selected_square, -1, 0, moves);
            AddSlidingMoves(board, selected_square, 0, 1, moves);
            AddSlidingMoves(board, selected_square, 0, -1, moves);
            break;
        }
        case PieceType::Queen: {
            AddSlidingMoves(board, selected_square, 1, 0, moves);
            AddSlidingMoves(board, selected_square, -1, 0, moves);
            AddSlidingMoves(board, selected_square, 0, 1, moves);
            AddSlidingMoves(board, selected_square, 0, -1, moves);
            AddSlidingMoves(board, selected_square, 1, 1, moves);
            AddSlidingMoves(board, selected_square, 1, -1, moves);
            AddSlidingMoves(board, selected_square, -1, 1, moves);
            AddSlidingMoves(board, selected_square, -1, -1, moves);
            break;
        }
        case PieceType::King: {
            int dirs[3] = {1, -1, 0};

            for (int i : dirs) {
                for (int j : dirs) {
                    if (!(i == 0 && j == 0) && Square{selected_square.file + i, selected_square.rank + j}.IsValid() && (!board.GetPiece(Square{selected_square.file + i, selected_square.rank + j}).has_value() || board.GetPiece(Square{selected_square.file + i, selected_square.rank + j}).value().color != piece.value().color)) {
                        moves.emplace_back(Move{selected_square, Square{selected_square.file + i, selected_square.rank + j}});
                    }
                }
            }
            break;
        }
    }
    
    return moves;
}

/** Returns true if the given color is currently in check. */
bool IsInCheck(const Board& board, Color color) {
    Square king_square;

    for (int i = 0; i < 64; i++) {
        std::optional<Piece> temp{board.GetPiece(Square{i / 8, i % 8})};
        if (temp.has_value() && temp.value().color == color && temp.value().type == PieceType::King) {
            king_square = Square{i / 8, i % 8};
        }
    }

    for (int i = 0; i < 64; i++) {
        std::optional<Piece> temp{board.GetPiece(Square{i / 8, i % 8})};
        if (temp.has_value() && temp.value().color != color && ContainsDestination(king_square, GetLegalMoves(board, Square{i / 8, i % 8}))) {
            return true;
        }
    }

    return false;
}

/** Returns true if the specified square is an end destination the given list of moves */
bool ContainsDestination(const Square& square, const std::vector<Move>& moves) {
    for (Move m : moves) {
        if (m.end_location.file == square.file && m.end_location.rank == square.rank)  {
            return true;
        }
    }
    
    return false;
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