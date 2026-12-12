#pragma once

#include <optional>
#include <variant>

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/View.hpp>
#include <SFML/System/Clock.hpp>
#include <SFML/System/Time.hpp>
#include <SFML/Window/Event.hpp>

#include "app/MacWindowFix.hpp"
#include "app/TreeLayout.hpp"
#include "graphics/GraphRender.hpp"
#include "math/graph/Graph.hpp"
#include "math/trees/AVLTree.hpp"
#include "math/trees/BinarySearchTree.hpp"
#include "math/trees/BinaryTree.hpp"
#include "math/trees/Tree.hpp"
#include "math/trees/TreeValidator.hpp"

namespace app {

enum class AppMode {
    GraphEdit,
    TreeAlgorithm

};

enum class InteractionState {
    Idle,
    DraggingNode,
    CreatingEdge
};

struct EditorSettings {
    //default values
    bool createNodeOnEdgeDrop = true;
    bool deleteNodeWithBackSpace = true;
};

using ActiveTree = std::variant<
    std::monostate,             // дерева нет (режим GraphEdit)
    math::trees::Tree,
    math::trees::BinaryTree,
    math::trees::BinarySearchTree,
    math::trees::AVLTree
    >;


class App {
private:
    sf::RenderWindow window;
    MacWindowFix macWindowFix;
    sf::View canvasView;
    sf::Clock deltaClock;
    bool isImGuiInitialized = false;

    AppMode mode = AppMode::GraphEdit;
    math::graph::Graph graph;
    ActiveTree activeTree;
    graphics::GraphRender graphRender;

    // Состояние интеракции пользователя на холсте
    InteractionState interactionState = InteractionState::Idle;
    std::optional<int> selectedNodeId;
    std::optional<int> interactionNodeId;
    sf::Vector2f dragOffset;

    //double click check
    sf::Clock lastEmptyClickClock;
    sf::Vector2i lastEmptyClickPixelPos;
    bool hasPendingEmptyClick = false;

    //editor settings
    EditorSettings settings;

    //tree validator
    std::optional<math::trees::ValidationResult> validationResult;

    // TODO: Позже добавить hoveredNodeId, draggedNodeId и экземпляр активного дерева (например, AVLTree)

public:
    App();
    ~App();

    // App владеет окном SFML и контекстом ImGui-SFML — копирование запрещено
    App(const App&) = delete;
    App& operator=(const App&) = delete;

    int run();

private:
    bool init();
    void shutdown();

    // Временная тестовая сцена (перенесена из main.cpp для проверки работы каркаса)
    void setupInitialScene();

    // Основные этапы одного кадра
    void processEvents();
    void update(sf::Time dt);
    void buildUI();
    void render();

    // Вспомогательные апдейты
    void updateCamera(sf::Time dt);

    // help buildUI functions
    void buildRightPanel();
    void buildStatusSection();
    void buildEditorSettings();
    void buildSelectedNodeSection();
    void buildAlgorithmSection();
    void buildGraphEditAlgorithmSection(); // Validate* / Build* + validationResult
    void buildTreeAlgorithmSection();      // Re-align, позже Insert / Delete / Traversals


    // Заготовки обработчиков ввода на холсте (вызываются с учётом WantCaptureMouse / WantCaptureKeyboard)
    void handleMouseButtonPressed(const sf::Event::MouseButtonEvent& mouseEvent);
    void handleMouseButtonReleased(const sf::Event::MouseButtonEvent& mouseEvent);
    void handleMouseMoved(const sf::Event::MouseMoveEvent& mouseEvent);
    void handleKeyPressed(const sf::Event::KeyEvent& keyEvent);

    //help functions
    void deleteSelectedNode();
    void deleteNode(int idToDelete);
    void setSelectedNode(std::optional<int> newId);
    void invalidateValidation();

    void applyLayoutPositions(const LayoutPositions& positions);
    void applyActiveTreeLayout();   //AI
    const char* getActiveTreeName() const;


    void enterTreeMode(const math::common::IDrawableStructure* tree);
    void exitTreeMode();

};

} // namespace app
