#include "app/TreeLayout.hpp"

#include "math/trees/BinaryTree.hpp"
#include "math/trees/Tree.hpp"

namespace app {

LayoutPositions computeTreeLayout(const math::trees::Tree& tree, const TreeLayoutConfig& /*config*/) {
    const math::trees::TreeNode* root = tree.getRoot();
    if (!root) {
        return {};
    }

    LayoutPositions positions;
    // TODO: Реализовать post-order раскладку по листьям от root
    // и сдвинуть все координаты так, чтобы корень оказался в config.rootPosition.
    return positions;
}

LayoutPositions computeTreeLayout(const math::trees::BinaryTree& tree, const TreeLayoutConfig& /*config*/) {
    const math::trees::BinaryTreeNode* root = tree.getRoot();
    if (!root) {
        return {};
    }

    LayoutPositions positions;
    // TODO: Реализовать in-order раскладку (left -> node -> right) от root
    // и сдвинуть все координаты так, чтобы корень оказался в config.rootPosition.
    return positions;
}

} // namespace app
