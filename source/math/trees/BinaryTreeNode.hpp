#pragma once

#include <memory>

namespace math::trees {

struct BinaryTreeNode {
    int id = 0;
    int value = 0;
    std::unique_ptr<BinaryTreeNode> left;
    std::unique_ptr<BinaryTreeNode> right;
    int height = 0;
};

} // namespace math::trees
