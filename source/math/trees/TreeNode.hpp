#pragma once

#include <vector>
#include <memory>

namespace math::trees {

struct TreeNode {
    int id = 0;
    int value = 0;
    std::vector<std::unique_ptr<TreeNode>> children;
};

} // namespace math::trees
