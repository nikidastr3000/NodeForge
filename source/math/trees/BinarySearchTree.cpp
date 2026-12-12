#include "math/trees/BinarySearchTree.hpp"

#include <queue>

#include "TreeValidator.hpp"
#include "math/graph/Graph.hpp"

namespace math::trees {

ValidationResult BinarySearchTree::buildFromGraph(const graph::Graph& graph, int rootId) {
    ValidationResult res = validateBST(graph, rootId);
    if (!res.isValid) {
        root.reset();
        return res;
    }

    root = std::make_unique<BinaryTreeNode>(rootId, graph.getNodeValue(rootId));

    std::queue<std::pair<BinaryTreeNode*, int>> queue;  //pair (node, the 'parent' node we came from)
    queue.emplace(root.get(), -1);

    while (!queue.empty()) {
        std::pair<BinaryTreeNode*, int> pair = queue.front(); queue.pop();
        BinaryTreeNode* current = pair.first;
        int parentId = pair.second;

        for (int neighbour: graph.getNeighbours(current->id)) {
            if (neighbour == parentId)
                continue;

            if (graph.getNodeValue(neighbour) < current->value) {
                current->left = std::make_unique<BinaryTreeNode>(neighbour, graph.getNodeValue(neighbour));
                queue.emplace(current->left.get(), current->id);
            } else {
                current->right = std::make_unique<BinaryTreeNode>(neighbour, graph.getNodeValue(neighbour));
                queue.emplace(current->right.get(), current->id);
            }

        }
    }

    return {true, "The Binary Search Tree was built successfully"};
}

void BinarySearchTree::addNode(int /*id*/, int /*value*/) {
    // TODO: Вставить вершину с заданными id и value в бинарное дерево поиска с учётом direction.
    // (Переопределяется в AVLTree, где вызывается на шаге 10 Sequence Diagram.)
}

} // namespace math::trees
