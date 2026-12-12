#pragma once

#include <unordered_map>

#include <SFML/System/Vector2.hpp>

#include "graphics/Constants.hpp"

namespace math::trees {
class Tree;
class BinaryTree;
}

namespace app {

struct TreeLayoutConfig {
    sf::Vector2f rootPosition{0.f, 0.f};
    float horizontalSpacing = graphics::DEFAULT_TREE_HORIZONTAL_SPACING;
    float verticalSpacing = graphics::DEFAULT_TREE_VERTICAL_SPACING;
};

using LayoutPositions = std::unordered_map<int, sf::Vector2f>;

// Вычисляет целевые мировые координаты вершин для произвольного N-арного дерева (post-order по листьям).
LayoutPositions computeTreeLayout(const math::trees::Tree& tree, const TreeLayoutConfig& config);   //AI

// Вычисляет целевые мировые координаты вершин для BinaryTree / BinarySearchTree / AVLTree (in-order).
LayoutPositions computeTreeLayout(const math::trees::BinaryTree& tree, const TreeLayoutConfig& config); //AI

} // namespace app
