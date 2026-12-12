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
    if (!root) return {};

    std::vector<math::common::Edge> edges;

    std::queue<const TreeNode*> queue;
    queue.push(root.get());

    while (!queue.empty()) {
        const TreeNode* current = queue.front(); queue.pop();

        for (const std::unique_ptr<TreeNode>& child: current->children) {
            edges.emplace_back(current->id, child->id);
            queue.push(child.get());
        }
    }

    return edges;
}

std::vector<math::common::NodeValue> Tree::getNodes() const {
    if (!root) return {};

    std::vector<math::common::NodeValue> nodes;

    std::queue<const TreeNode*> queue;
    queue.push(root.get());

    while (!queue.empty()) {
        const TreeNode* current = queue.front(); queue.pop();

        nodes.emplace_back(current->id, current->value);

        for (const std::unique_ptr<TreeNode>& child: current->children) {
            queue.push(child.get());
        }
    }

    return nodes;
}

} // namespace math::trees
