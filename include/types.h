#ifndef CHESS_TYPES_H_
#define CHESS_TYPES_H_

enum class Color { White, Black };

enum class PieceType { King, Queen, Rook, Knight, Bishop, Pawn };

struct Piece {
    Color color;
    PieceType type;
};

struct Square {
    int file = 0;
    int rank = 0;

    bool IsValid() const {
        return (file >= 0 && file <= 7) && (rank >= 0 && rank <= 7);
    }
};

struct Move {
    Square start_location;
    Square end_location;
};

#endif