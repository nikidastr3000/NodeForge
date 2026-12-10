#pragma once
#include <string>

#include "math/graph/Graph.hpp"

namespace math::trees {

struct ValidationResult {
    bool isValid = false;
    std::string reason; // например: "Graph contains a cycle" или "Valid BST"
};

ValidationResult validateTree(const math::graph::Graph& graph, int rootId);

ValidationResult validateBinaryTree(const math::graph::Graph& graph, int rootId);

ValidationResult validateBST(const math::graph::Graph& graph, int rootId);

} // namespace math::trees

