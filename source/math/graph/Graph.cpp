#include "math/graph/Graph.hpp"

#include <cassert>

namespace math::graph {

int Graph::addNode() {
    for (Node& node: nodes) {
        if (node.isAlive == false) {
            node.isAlive = true;
            node.value = node.id;
            node.neighbours.clear();
            aliveNodeCount++;
            return node.id;
        }
    }

    int newId = nextId++;
    nodes.emplace_back(newId, newId);
    aliveNodeCount++;
    return newId;
}

void Graph::addEdge(int fromId, int toId) {
    assert(fromId >= 0 && "fromId cannot be negative");
    assert(toId >= 0 && "toId cannot be negative");

    assert(fromId < nodes.size() && "fromId has to be in the range");
    assert(toId < nodes.size() && "toId has to be in the range");

    assert(nodes[fromId].isAlive && "the node(fromId) has to be alive");
    assert(nodes[toId].isAlive && "the node(toId) has to be alive");

    assert(fromId != toId && "loops are not allowed");
    assert(!hasEdge(fromId, toId) && "edge already exists");

    nodes[fromId].neighbours.emplace_back(toId);
    nodes[toId].neighbours.emplace_back(fromId);    //delete this line, if the graph is directed
    edgeCount++;
}

void Graph::removeNode(int id) {
    assert(id >= 0 && "id cannot be negative");
    assert(id < nodes.size() && "id has to be in the range");
    assert(nodes[id].isAlive && "the node has to be alive");


    for (int neighbourId: nodes[id].neighbours) {
        std::erase(nodes[neighbourId].neighbours, id);
        edgeCount--;
    }
    nodes[id].isAlive = false;
    nodes[id].neighbours.clear();
    nodes[id].value = 0;
    aliveNodeCount--;
}

void Graph::removeEdge(int fromId, int toId) {
    assert(fromId >= 0 && "fromId cannot be negative");
    assert(toId >= 0 && "toId cannot be negative");

    assert(fromId < nodes.size() && "fromId has to be in the range");
    assert(toId < nodes.size() && "toId has to be in the range");

    assert(nodes[fromId].isAlive && "the node(fromId) has to be alive");
    assert(nodes[toId].isAlive && "the node(toId) has to be alive");

    assert(hasEdge(fromId, toId) && "edge has to exist");

    std::erase(nodes[fromId].neighbours, toId);
    std::erase(nodes[toId].neighbours, fromId);     //delete this line, if the graph is directed

    edgeCount--;
}

bool Graph::hasNode(int id) const {
    if (id < 0 || id >= nodes.size())
        return false;

    if (!nodes[id].isAlive)
        return false;

    return true;
}

bool Graph::hasEdge(int fromId, int toId) const {
    assert(fromId >= 0 && "fromId cannot be negative");
    assert(toId >= 0 && "toId cannot be negative");

    assert(fromId < nodes.size() && "fromId has to be in the range");
    assert(toId < nodes.size() && "toId has to be in the range");

    assert(nodes[fromId].isAlive && "the node(fromId) has to be alive");
    assert(nodes[toId].isAlive && "the node(toId) has to be alive");

    for (int neighbour: nodes[fromId].neighbours) {
        if (neighbour == toId)
            return true;
    }

    return false;
}


std::vector<math::common::Edge> Graph::getEdges() const {
    std::vector<math::common::Edge> edges;
    for (int i = 0; i < nodes.size(); ++i) {
        for (int neighbourId: nodes[i].neighbours) {
            if (neighbourId > i) {   //to avoid duplicates // delete if the graph is directed
                edges.emplace_back(i, neighbourId);
            }
        }
    }

    return edges;
}

std::vector<math::common::NodeValue> Graph::getNodes() const {
    std::vector<math::common::NodeValue> valueNodes = {};
    valueNodes.reserve(nodes.size());

    for (const Node& graphNode: this->nodes) {
        if (graphNode.isAlive) {
            valueNodes.emplace_back(graphNode.id, graphNode.value);
        }
    }

    return valueNodes;
}

const std::vector<int> & Graph::getNeighbours(int id) const {
    assert(hasNode(id) && "The node has to exist");
    return nodes[id].neighbours;
}

std::size_t Graph::getNodeCount() const {
    return aliveNodeCount;
}

std::size_t Graph::getEdgeCount() const {
    return edgeCount;
}

int Graph::getNodeValue(int id) const {
    assert(id >= 0 && "id cannot be negative");
    assert(id < nodes.size() && "id has to be in the range");
    assert(nodes[id].isAlive && "the node has to be alive");

    return nodes[id].value;
}
void Graph::setNodeValue(int id, int value) {
    assert(id >= 0 && "id cannot be negative");
    assert(id < nodes.size() && "id has to be in the range");
    assert(nodes[id].isAlive && "the node has to be alive");

    nodes[id].value = value;

}

void Graph::rebuild(const std::vector<math::common::NodeValue>& /*nodes*/,
                    const std::vector<math::common::Edge>& /*edges*/) {
    // TODO: Sequence Diagram (шаг 15): перестроить граф из списков вершин и рёбер,
    // полученных от дерева при переходе обратно в режим редактирования ("editMode").
}

} // namespace math::graph
