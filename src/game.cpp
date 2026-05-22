#include "board.h"
#include "game.h"
#include "types.h"
#include "move_generator.h"
#include <algorithm>
#include <optional>
#include <iostream>

Game::Game() {
    current_turn_ = Color::White;
    board_.Setup();
}

const Board& Game::GetBoard() const {
    return board_;
}

const std::optional<Square>& Game::GetSelectedSquare() const {
    return selected_square_;
}

void Game::HandleClick(Square square) {
    if (!selected_square_.has_value() && board_.GetPiece(square).has_value() && board_.GetPiece(square).value().color == current_turn_) {
        selected_square_ = square;
    } else {
        if (!selected_square_.has_value()) {
            return;
        }

        if (selected_square_.value().file == square.file && selected_square_.value().rank == square.rank) {
            selected_square_ = std::nullopt;
        } else if (ContainsDestination(square, GetLegalMoves(board_, selected_square_.value()))) {
            board_.SetPiece(square, board_.GetPiece(selected_square_.value()));
            board_.SetPiece(selected_square_.value(), std::nullopt);
            current_turn_ = (current_turn_ == Color::White) ? Color::Black : Color::White;
            
            selected_square_ = std::nullopt;
        }
    }
}