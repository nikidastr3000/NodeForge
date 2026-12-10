#include "math/trees/TreeValidator.hpp"

#include <queue>
#include <unordered_set>

#include <optional>

namespace math::trees{

ValidationResult validateTree(const math::graph::Graph& graph, int rootId) {
    if (graph.getNodeCount() == 0) {
        return {false, "The graph is empty"};
    }
    if (!graph.hasNode(rootId)) {
        return {false, "Selected root node does not exist"};
    }

    std::unordered_set<int> visited;
    std::queue<std::pair<int, int>> queue;  //pair (node, the 'parent' node we came from)

    visited.insert(rootId);
    queue.push(std::pair(rootId, -1));

    while (!queue.empty()) {
        std::pair<int, int> pair = queue.front(); queue.pop();
        int current = pair.first;
        int parent = pair.second;

        for (int neighbour: graph.getNeighbours(current)) {
            if (!visited.contains(neighbour)) {
                visited.insert(neighbour);
                queue.push(std::pair(neighbour, current));
            } else if (neighbour != parent) {
                return {false, "The graph contains a cycle"};
            }
        }
    }

    if (visited.size() < graph.getNodeCount()) {
        return {false, "The graph is not connected"};
    }


    return {true, "The Graph is a Tree"};
}

ValidationResult validateBinaryTree(const math::graph::Graph &graph, int rootId) {
    ValidationResult treeRes = validateTree(graph, rootId);
    if (treeRes.isValid == false) {
        return treeRes;
    }

    for (math::common::NodeValue node: graph.getNodes()) {
        const std::size_t maxNeighbours = (node.id == rootId) ? 2 : 3;
        if (graph.getNeighbours(node.id).size() > maxNeighbours) {
            return {false, "Node (value " + std::to_string(node.value) + ") has more than 2 children"};
        }
    }

    return {true, "The Graph is a Binary Tree"};
}

ValidationResult validateBST(const math::graph::Graph& graph, int rootId) {
    ValidationResult binaryTreeCheck = validateBinaryTree(graph, rootId);
    if (binaryTreeCheck.isValid == false) {
        return binaryTreeCheck;
    }

    struct BSTCheckNode {
        int id;
        int parentId;
        std::optional<int> minVal; // значение должно быть строго > minVal (если задано)
        std::optional<int> maxVal; // значение должно быть строго < maxVal (если задано)
    };

    std::queue<BSTCheckNode> queue;
    queue.push({rootId, -1, std::nullopt, std::nullopt});

    while (!queue.empty()) {
        BSTCheckNode current = queue.front(); queue.pop();
        int currentValue = graph.getNodeValue(current.id);

        if (current.minVal.has_value() && currentValue <= current.minVal.value()) {
            return {false, "Node (value " + std::to_string(currentValue) +
                           ") must be > " + std::to_string(current.minVal.value())};
        }
        if (current.maxVal.has_value() && currentValue >= current.maxVal.value()) {
            return {false, "Node (value " + std::to_string(currentValue) +
                           ") must be < " + std::to_string(current.maxVal.value())};
        }

        bool hasLeftChild = false;
        bool hasRightChild = false;
        for (int neighbour: graph.getNeighbours(current.id)) {
            if (neighbour == current.parentId) {
                continue;
            }

            int childValue = graph.getNodeValue(neighbour);
            if (childValue == currentValue) {
                return {false, "There is a duplicate with the value " + std::to_string(childValue)};
            }

            if (childValue < currentValue) {
                if (hasLeftChild) {
                    return {false, "Two smaller child nodes on the node " + std::to_string(currentValue)};
                }

                hasLeftChild = true;
                queue.push({neighbour, current.id, current.minVal, currentValue});
                continue;
            }

            if (childValue > currentValue) {
                if (hasRightChild) {
                    return {false, "Two bigger child nodes on the node " + std::to_string(currentValue)};
                }

                hasRightChild = true;
                queue.push({neighbour, current.id, currentValue, current.maxVal});
                continue;
            }
        }
    }

    return {true, "The Graph is a Binary Search Tree"};
}

}
