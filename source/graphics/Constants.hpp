#pragma once
#include <SFML/Graphics/Color.hpp>

namespace graphics {
    inline constexpr float DEFAULT_NODE_X_COORD = 0.f;
    inline constexpr float DEFAULT_NODE_Y_COORD = 0.f;
    inline constexpr float DEFAULT_NODE_RADIUS = 20.f;
    inline const sf::Color DEFAULT_NODE_COLOR{0, 255, 0, 255};  //Green
    inline const sf::Color DEFAULT_EDGE_COLOR{0, 0, 0, 255};    //Black
    
    inline constexpr unsigned int DEFAULT_NODE_FONT_SIZE = 16;
    inline const sf::Color DEFAULT_NODE_TEXT_COLOR{0, 0, 0, 255}; // Black

    inline const sf::Color DEFAULT_PREVIEW_EDGE_COLOR{255, 0, 0};   //Red


}