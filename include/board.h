#ifndef CHESS_BOARD_H_
#define CHESS_BOARD_H_

#include "types.h"
#include <optional>

class Board {
public:
    void Setup();
    std::optional<Piece> GetPiece(Square) const;
    void SetPiece(Square, std::optional<Piece>);

private:
    std::optional<Piece> squares_[8][8];
};

#endif