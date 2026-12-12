#pragma once

#include <vector>
#include <memory>

#include "math/common/Edge.hpp"
#include "math/common/IDrawableStructure.hpp"
#include "math/common/NodeValue.hpp"
#include "math/trees/TreeNode.hpp"
#include "math/trees/TreeValidator.hpp"

namespace math::graph {
    class Graph;
}

namespace math::trees {

class Tree : public math::common::IDrawableStructure {
private:
    std::unique_ptr<TreeNode> root = nullptr;

public:
    // TODO: На Class Diagram указана заглушка `+ method(type): type` с неопределённым именем и типами.
    // Требуется уточнить сигнатуру метода или удалить шаблонный элемент диаграммы.

    ValidationResult buildFromGraph(const math::graph::Graph& graph, int rootId);

    const TreeNode* getRoot() const;

    std::vector<math::common::Edge> getEdges() const override;
    std::vector<math::common::NodeValue> getNodes() const override;
};

} // namespace math::trees
