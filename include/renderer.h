#ifndef CHESS_RENDERER_H_
#define CHESS_RENDERER_H_

#include "game.h"
#include <SFML/Graphics.hpp>

class Renderer {
public:
    Renderer(const Game& game, sf::RenderWindow& window);
    void Draw();

private:
    const Game& game_;
    sf::RenderWindow& window_;
    sf::Texture textures_[2][6];
};

#endif