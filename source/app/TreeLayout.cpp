#include "app/TreeLayout.hpp"

#include <memory>

#include "math/trees/BinaryTree.hpp"
#include "math/trees/Tree.hpp"

namespace app {

namespace {

//AI
// Сдвигает все вычисленные локальные координаты так, чтобы корень оказался ровно в targetRootPosition.
void shiftToRootPosition(LayoutPositions& positions, int rootId, const sf::Vector2f& targetRootPosition) {
    const sf::Vector2f offset = targetRootPosition - positions.at(rootId);
    for (auto& [id, pos] : positions) {
        pos += offset;
    }
}

//AI
// Post-order DFS для произвольного N-арного дерева:
// сначала раскладываем всех детей, а родителя ставим строго по центру между первым и последним ребёнком.
// Возвращает локальную координату X текущего узла.
float layoutGeneralTreeNode(
    const math::trees::TreeNode* node,
    int depth,
    int& nextLeafCol,
    const TreeLayoutConfig& config,
    LayoutPositions& positions
) {
    float x = 0.f;

    if (node->children.empty()) {
        // Базовый случай (лист): выделяем следующую свободную колонку справа.
        x = static_cast<float>(nextLeafCol) * config.horizontalSpacing;
        ++nextLeafCol;
    } else {
        // Внутренний узел: рекурсивно раскладываем детей и запоминаем X первого и последнего.
        float firstChildX = 0.f;
        float lastChildX = 0.f;
        bool hasChild = false;

        for (const std::unique_ptr<math::trees::TreeNode>& child : node->children) {
            if (!child) {
                continue;
            }

            const float childX = layoutGeneralTreeNode(
                child.get(), depth + 1, nextLeafCol, config, positions
            );

            if (!hasChild) {
                firstChildX = childX;
                hasChild = true;
            }
            lastChildX = childX;
        }

        if (!hasChild) {
            // Защита на случай, если в векторе children оказались только пустые указатели.
            x = static_cast<float>(nextLeafCol) * config.horizontalSpacing;
            ++nextLeafCol;
        } else {
            x = (firstChildX + lastChildX) / 2.f;
        }
    }

    const float y = static_cast<float>(depth) * config.verticalSpacing;
    positions[node->id] = {x, y};
    return x;
}

//AI
// In-order DFS (left -> node -> right) для бинарных деревьев (BinaryTree / BST / AVL):
// каждый узел получает уникальную колонку nextCol, поэтому узлы никогда не перекрываются,
// а левый и правый дети всегда располагаются по разные стороны от родителя.
void layoutBinaryTreeNode(
    const math::trees::BinaryTreeNode* node,
    int depth,
    int& nextCol,
    const TreeLayoutConfig& config,
    LayoutPositions& positions
) {
    if (!node) {
        return;
    }

    // 1. Сначала раскладываем всё левое поддерево.
    layoutBinaryTreeNode(node->left.get(), depth + 1, nextCol, config, positions);

    // 2. Ставим текущий узел в следующую свободную колонку.
    const float x = static_cast<float>(nextCol) * config.horizontalSpacing;
    const float y = static_cast<float>(depth) * config.verticalSpacing;
    positions[node->id] = {x, y};
    ++nextCol;

    // 3. Затем раскладываем всё правое поддерево.
    layoutBinaryTreeNode(node->right.get(), depth + 1, nextCol, config, positions);
}

} // namespace

//AI
LayoutPositions computeTreeLayout(const math::trees::Tree& tree, const TreeLayoutConfig& config) {
    const math::trees::TreeNode* root = tree.getRoot();
    if (!root) {
        return {};
    }

    LayoutPositions positions;
    int nextLeafCol = 0;

    layoutGeneralTreeNode(root, 0, nextLeafCol, config, positions);
    shiftToRootPosition(positions, root->id, config.rootPosition);

    return positions;
}

//AI
LayoutPositions computeTreeLayout(const math::trees::BinaryTree& tree, const TreeLayoutConfig& config) {
    const math::trees::BinaryTreeNode* root = tree.getRoot();
    if (!root) {
        return {};
    }

    LayoutPositions positions;
    int nextCol = 0;

    layoutBinaryTreeNode(root, 0, nextCol, config, positions);
    shiftToRootPosition(positions, root->id, config.rootPosition);

    return positions;
}

} // namespace app
