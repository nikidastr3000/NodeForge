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
    // TODO: Sequence Diagram (шаг 14): вернуть список рёбер дерева в формате std::vector<Edge>
    // для передачи в Graph::rebuild при возврате в режим редактирования ("editMode") и для отрисовки.
    return {}; // TODO
}

std::vector<math::common::NodeValue> BinaryTree::getNodes() const {
    // TODO: Sequence Diagram (шаг 13): вернуть список вершин дерева (id и value) в формате std::vector<NodeValue>
    // для передачи в Graph::rebuild при возврате в режим редактирования ("editMode") и для отрисовки.
    return {}; // TODO
}

} // namespace math::trees
