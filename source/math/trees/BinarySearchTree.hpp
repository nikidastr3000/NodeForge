#pragma once

#include "math/trees/BinaryTree.hpp"

namespace math::trees {

class BinarySearchTree : public BinaryTree {
private:
    int direction = 0;

public:

    ValidationResult buildFromGraph(const graph::Graph& graph, int rootId) override;


    virtual void addNode(int id, int value);
};

} // namespace math::trees
