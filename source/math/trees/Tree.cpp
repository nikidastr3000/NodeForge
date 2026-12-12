#include "math/trees/Tree.hpp"

#include <queue>

#include "TreeValidator.hpp"
#include "math/graph/Graph.hpp"


namespace math::trees {

ValidationResult Tree::buildFromGraph(const math::graph::Graph& graph, int rootId) {
    ValidationResult res = validateTree(graph, rootId);
    if (!res.isValid) {
        root.reset();
        return res;
    }

    root = std::make_unique<TreeNode>(rootId, graph.getNodeValue(rootId));

    std::queue<std::pair<TreeNode*, int>> queue;  //pair (node, the 'parent' node we came from)
    queue.emplace(root.get(), -1);

    while (!queue.empty()) {
        std::pair<TreeNode*, int> pair = queue.front(); queue.pop();
        TreeNode* current = pair.first;
        int parentId = pair.second;

        for (int neighbour: graph.getNeighbours(current->id)) {
            if (neighbour == parentId)
                continue;

            current->children.emplace_back(std::make_unique<TreeNode>(neighbour, graph.getNodeValue(neighbour)));
            queue.emplace(current->children.back().get(), current->id);
        }
    }

    return {true, "The Tree was built successfully"};
}

const TreeNode* Tree::getRoot() const {
    return root.get();
}

std::vector<math::common::Edge> Tree::getEdges() const {
    // TODO: Обойти дерево от root и вернуть список рёбер в формате std::vector<Edge> для IDrawableStructure.
    // (На Sequence Diagram класс Tree напрямую не участвует.)
    std::vector<math::common::Edge> edges;

    std::queue<TreeNode> queue;
    // queue.push(root.);

    return {}; // TODO
}

std::vector<math::common::NodeValue> Tree::getNodes() const {
    // TODO: Обойти дерево от root и вернуть список вершин (id и value) в формате std::vector<NodeValue> для IDrawableStructure.
    // (На Sequence Diagram класс Tree напрямую не участвует.)
    return {}; // TODO
}

} // namespace math::trees
