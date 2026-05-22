#ifndef CHESS_GAME_H_
#define CHESS_GAME_H_

#include "board.h"
#include "types.h"
#include <optional>

class Game {
public:
    Game();
    const Board& GetBoard() const;
    const std::optional<Square>& GetSelectedSquare() const;
    void HandleClick(Square);
private:
    Board board_;
    Color current_turn_;
    std::optional<Square> selected_square_;
};

#endif