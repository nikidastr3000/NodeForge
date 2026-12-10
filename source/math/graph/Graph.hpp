#pragma once

#include <vector>

#include "math/common/Edge.hpp"
#include "math/common/IDrawableStructure.hpp"
#include "math/common/NodeValue.hpp"
#include "math/graph/Node.hpp"

namespace math::graph {

class Graph : public math::common::IDrawableStructure {
private:
    std::vector<Node> nodes = {};
    int nextId = 0;

    std::size_t aliveNodeCount = 0;
    std::size_t edgeCount = 0;

public:
    int addNode();
    void addEdge(int fromId, int toId);

    void removeNode(int id);
    void removeEdge(int fromId, int toId);


    bool hasNode(int id) const;
    bool hasEdge(int fromId, int toId) const;

    std::vector<math::common::Edge> getEdges() const override;
    std::vector<math::common::NodeValue> getNodes() const override;

    const std::vector<int>& getNeighbours(int id) const;

    std::size_t getNodeCount() const override;
    std::size_t getEdgeCount() const override;

    int getNodeValue(int id) const;
    void setNodeValue(int id, int value);

    void rebuild(const std::vector<math::common::NodeValue>& nodes, const std::vector<math::common::Edge>& edges);


    // TODO: Расхождение с Sequence Diagram (шаг 5): вызывается `checkForAVLTree()` с возвратом bool (`return true`),
    // но метод отсутствует на Class Diagram. Требуется уточнить сигнатуру и добавить в диаграмму классов.

    // TODO: Расхождение с Sequence Diagram (шаг 19): вызывается `delNode(id)`,
    // но метод отсутствует на Class Diagram. Требуется уточнить сигнатуру и добавить в диаграмму классов.

    Graph() = default;

private:

};

} // namespace math::graph
