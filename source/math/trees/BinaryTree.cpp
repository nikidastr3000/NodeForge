#include "math/trees/BinaryTree.hpp"

#include <queue>

#include "TreeValidator.hpp"
#include "math/graph/Graph.hpp"

namespace math::trees{

ValidationResult BinaryTree::buildFromGraph(const graph::Graph& graph, int rootId) {
    ValidationResult res = validateBinaryTree(graph, rootId);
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

            if (!current->left) {
                current->left = std::make_unique<BinaryTreeNode>(neighbour, graph.getNodeValue(neighbour));
                queue.emplace(current->left.get(), current->id);
            } else {
                current->right = std::make_unique<BinaryTreeNode>(neighbour, graph.getNodeValue(neighbour));
                queue.emplace(current->right.get(), current->id);
            }

        }
    }

    return {true, "The Binary Tree was built successfully"};

}

const BinaryTreeNode* BinaryTree::getRoot() const {
    return root.get();
}

void BinaryTree::addNode(int /*value*/) {
    // TODO: Добавить вершину в бинарное дерево.
    // (На Sequence Diagram шаг 10 вызывается двухпараметрический вариант addNode(id, value) у AVLTree.)
}

std::vector<math::common::Edge> BinaryTree::getEdges() const {
    if (!root) return {};

    std::vector<math::common::Edge> edges;

    std::queue<const BinaryTreeNode*> queue;
    queue.push(root.get());

    while (!queue.empty()) {
        const BinaryTreeNode* current = queue.front(); queue.pop();

        if (current->left) {
            edges.emplace_back(current->id, current->left->id);
            queue.push(current->left.get());
        }
        if (current->right) {
            edges.emplace_back(current->id, current->right->id);
            queue.push(current->right.get());
        }
    }

    return edges;
}

std::vector<math::common::NodeValue> BinaryTree::getNodes() const {
    if (!root) return {};

    std::vector<math::common::NodeValue> nodes;

    std::queue<const BinaryTreeNode*> queue;
    queue.push(root.get());

    while (!queue.empty()) {
        const BinaryTreeNode* current = queue.front(); queue.pop();

        nodes.emplace_back(current->id, current->value);

        if (current->left) {
            queue.push(current->left.get());
        }
        if (current->right) {
            queue.push(current->right.get());
        }
    }

    return nodes;
}

} // namespace math::trees
