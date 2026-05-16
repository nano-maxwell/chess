#include <SFML/Graphics.hpp>
#include <iostream>
#include "renderer.h"

Renderer::Renderer(Board& board, sf::RenderWindow& window) : board_(board), window_(window) {
    /* Order of lists matches enum declaration order */
    const char* color_names[] = {"white", "black"};
    const char* type_names[] = {"king", "queen", "rook", "knight", "bishop", "pawn"};

    for (int color = 0; color < 2; color++) {
        for (int type = 0; type < 6; type++) {
            /* Build asset path */
            std::string path = "assets/" + std::string(color_names[color]) + "_" + std::string(type_names[type]) + ".png";

            if (!textures_[color][type].loadFromFile(path)) {
                std::cout << "failed to load" << path << std::endl;
                return;
            }
        }
    }

}

void Renderer::Draw() {
    for (int rank = 0; rank < 8; rank++) {
        for (int file = 0; file < 8; file++) {
            sf::RectangleShape rect(sf::Vector2f(100.f, 100.f));

            if ((rank + file) % 2 == 0) {
                rect.setFillColor(sf::Color(125, 135, 150));
            } else {
                rect.setFillColor(sf::Color(232, 235, 239));
            }

            rect.setPosition(sf::Vector2f(file * 100, rank * 100));
            window_.draw(rect);

            auto piece = board_.GetPiece(Square{file, rank});
            if (piece.has_value()) {
                sf::Sprite sprite (textures_[static_cast<int>(piece.value().color)][static_cast<int>(piece.value().type)]);
                sprite.setPosition(sf::Vector2f(file * 100 + 20, rank * 100 + 20));
                window_.draw(sprite);
            }
        }
    }
}