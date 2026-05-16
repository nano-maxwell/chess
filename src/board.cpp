#include "board.h"
#include "types.h"

void Board::Setup() {
    squares_[0][0] = Piece{Color::White, PieceType::Rook};
    squares_[0][1] = Piece{Color::White, PieceType::Knight};
    squares_[0][2] = Piece{Color::White, PieceType::Bishop};
    squares_[0][3] = Piece{Color::White, PieceType::Queen};
    squares_[0][4] = Piece{Color::White, PieceType::King};
    squares_[0][5] = Piece{Color::White, PieceType::Bishop};
    squares_[0][6] = Piece{Color::White, PieceType::Knight};
    squares_[0][7] = Piece{Color::White, PieceType::Rook};

    squares_[7][0] = Piece{Color::Black, PieceType::Rook};
    squares_[7][1] = Piece{Color::Black, PieceType::Knight};
    squares_[7][2] = Piece{Color::Black, PieceType::Bishop};
    squares_[7][3] = Piece{Color::Black, PieceType::Queen};
    squares_[7][4] = Piece{Color::Black, PieceType::King};
    squares_[7][5] = Piece{Color::Black, PieceType::Bishop};
    squares_[7][6] = Piece{Color::Black, PieceType::Knight};
    squares_[7][7] = Piece{Color::Black, PieceType::Rook};

    /* Loop through ranks 1-6. Rows 1 & 6 hold pawns (white and black, respectively) while the others hold no piece (std::nullopt) */
    for (int rank = 1; rank <= 6; rank++) {
        for (int file = 0; file < 8; file++) {
            if (rank == 1) {
                squares_[rank][file] = Piece{Color::White, PieceType::Pawn};
            } else if (rank == 6) {
                squares_[rank][file] = Piece{Color::Black, PieceType::Pawn};
            } else {
                squares_[rank][file] = std::nullopt;
            }
        }
    }
}

std::optional<Piece> Board::GetPiece(Square square) const {
    return squares_[square.rank][square.file];
}

void Board::SetPiece(Square square, std::optional<Piece> piece) {
    squares_[square.rank][square.file] = piece;
}