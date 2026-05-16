#pragma once
#include "board.h"
#include <SFML/Graphics.hpp>

class Renderer {
public:
    Renderer(Board& board, sf::RenderWindow& window);
    void Draw();

private:
    Board& board_;
    sf::RenderWindow& window_;
    sf::Texture textures_[2][6];
};