#include "app/App.hpp"

#include <algorithm>
#include <iostream>
#include <type_traits>
#include <cassert>

#include <SFML/Graphics/Color.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <imgui-SFML.h>
#include <imgui.h>

namespace app {

namespace {
constexpr unsigned int DEFAULT_WINDOW_WIDTH = 800;
constexpr unsigned int DEFAULT_WINDOW_HEIGHT = 600;
constexpr unsigned int DEFAULT_FPS_LIMIT = 60;

constexpr float DEFAULT_CAMERA_SPEED = 300.f;    //in pixels/second

constexpr float DOUBLE_CLICK_MAX_SECONDS = 0.35f;
constexpr int DOUBLE_CLICK_MAX_DISTANCE_PX = 6;

constexpr float DEFAULT_RIGHT_PANEL_SIZE = 0.50f;   //ratio of the main window size

} // anonym namespace - the variables can be seen only in this file

App::App()
    : window(sf::VideoMode(DEFAULT_WINDOW_WIDTH, DEFAULT_WINDOW_HEIGHT), "NodeForge"),
      canvasView(window.getDefaultView()) {
    window.setFramerateLimit(DEFAULT_FPS_LIMIT);
    graphRender.setDrawableStructure(&graph);
}

App::~App() {
    shutdown();
}

int App::run() {
    if (!init()) {
        return 1;
    }

    setupInitialScene();
    deltaClock.restart();

    while (window.isOpen()) {
        processEvents();

        const sf::Time dt = deltaClock.restart();
        update(dt);
        buildUI();
        render();
    }

    shutdown();
    return 0;
}

bool App::init() {
    macWindowFix.attach(window.getSystemHandle());

    if (!ImGui::SFML::Init(window)) {
        std::cerr << "Failed to initialize ImGui-SFML\n";
        return false;
    }
    isImGuiInitialized = true;


    if (!graphRender.loadFont("assets/fonts/Roboto-Medium.ttf")) {
        std::cerr << "Failed to load node font\n";
        return false;
    }

    return true;
}

void App::shutdown() {
    macWindowFix.detach();

    if (isImGuiInitialized) {
        ImGui::SFML::Shutdown();
        isImGuiInitialized = false;
    }
}

void App::setupInitialScene() {
    auto createNode = [this](int value, float x, float y) {
        const int id = graph.addNode();
        graph.setNodeValue(id, value);
        graphRender.addNodeVisual(id, x, y);
        return id;
    };

    // Небольшое валидное BST (и AVL) из 6 вершин для удобного тестирования:
    //        50
    //       /  \
    //     30    70
    //    /  \     \
    //  20    40    80
    const int n50 = createNode(50, 200.f, 90.f);
    const int n30 = createNode(30, 120.f, 165.f);
    const int n70 = createNode(70, 305.f, 150.f);
    const int n20 = createNode(20, 65.f, 260.f);
    const int n40 = createNode(40, 175.f, 240.f);
    const int n80 = createNode(80, 330.f, 265.f);

    graph.addEdge(n50, n30);
    graph.addEdge(n50, n70);
    graph.addEdge(n30, n20);
    graph.addEdge(n30, n40);
    graph.addEdge(n70, n80);

    selectedNodeId = n50;
}

void App::processEvents() {
    sf::Event event{};

    while (window.pollEvent(event)) {
        ImGui::SFML::ProcessEvent(window, event);

        // 1. Системные события окна обрабатываются всегда
        if (event.type == sf::Event::Closed) {
            macWindowFix.detach();
            window.close();
            continue;
        }

        if (event.type == sf::Event::Resized) {
            canvasView.setSize(
                static_cast<float>(event.size.width),
                static_cast<float>(event.size.height)
            );
        }

        // 2. Отпускание кнопок мыши обрабатывается всегда, чтобы не «залипал» drag-and-drop
        if (event.type == sf::Event::MouseButtonReleased) {
            handleMouseButtonReleased(event.mouseButton);
        }

        const ImGuiIO& io = ImGui::GetIO();

        // 3. События мыши на холсте — только если курсор не над UI
        if (!io.WantCaptureMouse) {
            if (event.type == sf::Event::MouseButtonPressed) {
                handleMouseButtonPressed(event.mouseButton);
            } else if (event.type == sf::Event::MouseMoved) {
                handleMouseMoved(event.mouseMove);
            }
            // TODO: Добавить обработку sf::Event::MouseWheelScrolled для зума canvasView
        }

        // 4. Горячие клавиши холста — только если фокус не в поле ввода UI
        if (!io.WantCaptureKeyboard) {
            if (event.type == sf::Event::KeyPressed) {
                handleKeyPressed(event.key);
            }
        }
    }
}

void App::update(sf::Time dt) {
    ImGui::SFML::Update(window, dt);


    updateCamera(dt);


    // TODO: Обновление таймеров и плавных анимаций алгоритмов с использованием dt.asSeconds()
}

void App::buildUI() {
    //ImGui::ShowDemoWindow();

    // TODO: Панель переключения режимов, ввод value, кнопки добавления/удаления и управления алгоритмами
    buildRightPanel();

    //ImGui::End();
}



void App::render() {
    window.clear(sf::Color::White);

    window.setView(canvasView);

    if (interactionState == InteractionState::CreatingEdge && interactionNodeId.has_value()) {
        const sf::Vector2f mouseWorldPos = window.mapPixelToCoords(
            sf::Mouse::getPosition(window),
            canvasView
        );
        graphRender.renderPreviewEdge(window, interactionNodeId.value(), mouseWorldPos);
    }

    graphRender.render(window, selectedNodeId);

    window.setView(window.getDefaultView());
    ImGui::SFML::Render(window);

    window.display();
}

// Вспомогательные апдейты
void App::updateCamera(sf::Time dt) {
    if (!window.hasFocus() || ImGui::GetIO().WantCaptureKeyboard) {
        return;
    }

    sf::Vector2f direction(0.f, 0.f);
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::W) || sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
        direction.y -= 1.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::S) || sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
        direction.y += 1.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
        direction.x -= 1.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
        direction.x += 1.f;

    canvasView.move(direction * DEFAULT_CAMERA_SPEED * dt.asSeconds());
}


// help buildUI functions

void App::buildRightPanel() {
    const ImVec2 displaySize = ImGui::GetIO().DisplaySize;
    const float panelWidth = std::clamp(displaySize.x * DEFAULT_RIGHT_PANEL_SIZE, 240.f, 420.f);

    ImGui::SetNextWindowPos(ImVec2(displaySize.x - panelWidth, 0.f), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(panelWidth, displaySize.y), ImGuiCond_Always);

    const ImGuiWindowFlags panelFlags =
        ImGuiWindowFlags_NoMove |      // нельзя утащить мышкой
        ImGuiWindowFlags_NoResize |    // нельзя менять размер мышкой
        ImGuiWindowFlags_NoCollapse;   // убрать встроенную стрелочку сворачивания

    // Чтобы у пристыкованной панели были прямые углы без скругления
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.f);

    if (ImGui::Begin("NodeForge", nullptr, panelFlags)) {
        ImGui::SeparatorText("Status");
        ImGui::SetItemTooltip("General info");
        buildStatusSection();
        ImGui::Spacing();
        ImGui::Spacing();

        ImGui::SeparatorText("Editor Setting");
        ImGui::SetItemTooltip("General settings");
        buildEditorSettings();
        ImGui::Spacing();
        ImGui::Spacing();

        ImGui::SeparatorText("Selected Node");
        ImGui::SetItemTooltip("Info about selected Node");
        buildSelectedNodeSection();
        ImGui::Spacing();
        ImGui::Spacing();

        ImGui::SeparatorText("Algorithm Section");
        ImGui::SetItemTooltip("Algorithms");
        buildAlgorithmSection();
        ImGui::Spacing();
        ImGui::Spacing();
    }
    ImGui::End();
    ImGui::PopStyleVar();
}

void App::buildStatusSection() {
    const char* sMode = "Empty";
    const char* sTooltip = "Empty";
    switch (mode) {
        case AppMode::GraphEdit:
            sMode = "Edit";
            sTooltip = "Mode, when you can edit the tree on the screen";
            break;
        case AppMode::TreeAlgorithm:
            sMode = "Algorithm";
            sTooltip = "Mode, when you have a valid tree on the screen, so you can run algorithms";
            break;
    }

    ImGui::Text("%s Mode", sMode);
    ImGui::SetItemTooltip("%s", sTooltip);

    if (mode == AppMode::TreeAlgorithm) {
        ImGui::SameLine();
        if (ImGui::Button("Back to Edit Mode")) {
            exitTreeMode();
        }
    }

    ImGui::Spacing();
    ImGui::Spacing();

    if (ImGui::BeginTable("##status_counts", 2, ImGuiTableFlags_BordersInnerV)) {
        ImGui::TableNextRow();

        ImGui::TableNextColumn();
        ImGui::Text("Nodes: %zu", graph.getNodeCount());

        ImGui::TableNextColumn();
        ImGui::Text("Edges: %zu", graph.getEdgeCount());

        ImGui::EndTable();
    }

}

void App::buildEditorSettings() {
    ImGui::Checkbox("Create node on edge drop", &settings.createNodeOnEdgeDrop);
    ImGui::Checkbox("Delete selected node with backspace or delete", &settings.deleteNodeWithBackSpace);
}

void App::buildSelectedNodeSection() {
    if (!selectedNodeId.has_value()) {
        ImGui::Text("No node is selected!");
        return;
    }

    ImGui::BeginDisabled(mode != AppMode::GraphEdit);
    int value = graph.getNodeValue(selectedNodeId.value());
    if (ImGui::InputInt("Value", &value)) {
        graph.setNodeValue(selectedNodeId.value(), value);

        invalidateValidation();
    }

    ImGui::Spacing();

    const float fullWidth = ImGui::GetContentRegionAvail().x;
    if (ImGui::Button("Delete", ImVec2(fullWidth, 0.f))) {
        deleteSelectedNode();
    }

    ImGui::EndDisabled();
}

//AI
void App::buildAlgorithmSection() {
    switch (mode) {
        case AppMode::GraphEdit:
            buildGraphEditAlgorithmSection(); // Validate* / Build* + validationResult
            break;
        case AppMode::TreeAlgorithm:
            buildTreeAlgorithmSection();      // Re-align, позже Insert / Delete / Traversals
            break;
    }


}

void App::buildGraphEditAlgorithmSection() {
    if (!selectedNodeId.has_value()) {
        ImGui::Text("No node is selected!");
        return;
    }

    if (ImGui::BeginTable("##tree_build_table", 2, ImGuiTableFlags_BordersInnerV)) {
        ImGui::TableNextRow();
        ImGui::TableNextColumn();
        if (ImGui::Button("Validate Tree")) {
            validationResult = math::trees::validateTree(graph, selectedNodeId.value());
        }

        ImGui::TableNextColumn();
        if (ImGui::Button("Build Tree")) {
            activeTree = math::trees::Tree{};
            if (auto* tree = std::get_if<math::trees::Tree>(&activeTree)) {
                validationResult = tree->buildFromGraph(graph, selectedNodeId.value());
                if (!validationResult->isValid) {
                    activeTree = std::monostate{};
                    graphRender.setDrawableStructure(&graph);
                    mode = AppMode::GraphEdit;
                } else {
                    enterTreeMode(tree);
                }
            }
        }


        ImGui::TableNextRow();
        ImGui::TableNextColumn();
        if (ImGui::Button("Validate Binary Tree")) {
            validationResult = math::trees::validateBinaryTree(graph, selectedNodeId.value());
        }

        ImGui::TableNextColumn();
        if (ImGui::Button("Build Binary Tree")) {
            activeTree = math::trees::BinaryTree{};
            if (auto* tree = std::get_if<math::trees::BinaryTree>(&activeTree)) {
                validationResult = tree->buildFromGraph(graph, selectedNodeId.value());
                if (!validationResult->isValid) {
                    activeTree = std::monostate{};
                    graphRender.setDrawableStructure(&graph);
                    mode = AppMode::GraphEdit;
                } else {
                    enterTreeMode(tree);
                }
            }
        }


        ImGui::TableNextRow();
        ImGui::TableNextColumn();
        if (ImGui::Button("Validate Binary Search Tree")) {
            validationResult = math::trees::validateBST(graph, selectedNodeId.value());
        }

        ImGui::TableNextColumn();
        if (ImGui::Button("Build Binary Search Tree")) {
            activeTree = math::trees::BinarySearchTree{};
            if (auto* tree = std::get_if<math::trees::BinarySearchTree>(&activeTree)) {
                validationResult = tree->buildFromGraph(graph, selectedNodeId.value());
                if (!validationResult->isValid) {
                    activeTree = std::monostate{};
                    graphRender.setDrawableStructure(&graph);
                    mode = AppMode::GraphEdit;
                } else {
                    enterTreeMode(tree);
                }
            }
        }

        ImGui::EndTable();
    }


    if (validationResult.has_value()) {
        ImGui::PushStyleColor(ImGuiCol_Text,
            validationResult->isValid ? ImVec4(0.f, 1.f, 0.f, 1.f) : ImVec4(1.f, 0.f, 0.f, 1.f));
        ImGui::TextWrapped("%s", validationResult->reason.c_str());
        ImGui::PopStyleColor();
    }
}

void App::buildTreeAlgorithmSection() {
    ImGui::TextColored({0.0f, 1.0f, 1.0f, 1.0f},"Active tree: %s", getActiveTreeName());
    ImGui::Spacing();

    if (ImGui::Button("Re-align Tree")) {
        applyActiveTreeLayout();
    }
}


// Handlers
void App::handleMouseButtonPressed(const sf::Event::MouseButtonEvent& mouseEvent) {
    sf::Vector2f mouseWorldPos = window.mapPixelToCoords(
        sf::Vector2i(mouseEvent.x, mouseEvent.y),
        canvasView
    );
    std::optional<int> hit = graphRender.getNodeAt(mouseWorldPos);

    const bool isShiftPressed =
    sf::Keyboard::isKeyPressed(sf::Keyboard::LShift) ||
    sf::Keyboard::isKeyPressed(sf::Keyboard::RShift);

    const bool isEdgeGesture =
        (mouseEvent.button == sf::Mouse::Right) ||
        (mouseEvent.button == sf::Mouse::Left && isShiftPressed);

    if (isEdgeGesture) {
        hasPendingEmptyClick = false;

        if (mode == AppMode::GraphEdit && hit.has_value()) {
            interactionState = InteractionState::CreatingEdge;
            interactionNodeId = hit;
        }
        return;
    }

    if (mouseEvent.button == sf::Mouse::Left) {
        if (hit.has_value()) {
            setSelectedNode(hit);

            interactionNodeId = hit;
            interactionState = InteractionState::DraggingNode;
            dragOffset = graphRender.getNodePosition(hit.value()) - mouseWorldPos;

            hasPendingEmptyClick = false;
        } else {
            setSelectedNode(std::nullopt);

            interactionNodeId = std::nullopt;
            interactionState = InteractionState::Idle;

            const sf::Vector2i clickPixelPos(mouseEvent.x, mouseEvent.y);
            const int dx = clickPixelPos.x - lastEmptyClickPixelPos.x;
            const int dy = clickPixelPos.y - lastEmptyClickPixelPos.y;

            const bool isCloseEnough =
                (dx * dx + dy * dy) <= (DOUBLE_CLICK_MAX_DISTANCE_PX * DOUBLE_CLICK_MAX_DISTANCE_PX);
            const bool isFastEnough =
                lastEmptyClickClock.getElapsedTime().asSeconds() <= DOUBLE_CLICK_MAX_SECONDS;

            if (hasPendingEmptyClick && isCloseEnough && isFastEnough && mode == AppMode::GraphEdit) {
                const int newId = graph.addNode();
                graphRender.addNodeVisual(newId, mouseWorldPos.x, mouseWorldPos.y);
                selectedNodeId = newId;
                hasPendingEmptyClick = false;

                invalidateValidation();
            }
            else {
                lastEmptyClickPixelPos = clickPixelPos;
                lastEmptyClickClock.restart();
                hasPendingEmptyClick = (mode == AppMode::GraphEdit);
            }
        }
    }


}

void App::handleMouseButtonReleased(const sf::Event::MouseButtonEvent& mouseEvent) {
    if (interactionState == InteractionState::DraggingNode && mouseEvent.button == sf::Mouse::Left) {
        interactionState = InteractionState::Idle;
        interactionNodeId = std::nullopt;
    }

    if (interactionState == InteractionState::CreatingEdge &&
        (mouseEvent.button == sf::Mouse::Right || mouseEvent.button == sf::Mouse::Left)) {
        if (interactionNodeId.has_value() && !ImGui::GetIO().WantCaptureMouse) {
            const sf::Vector2f mouseWorldPos = window.mapPixelToCoords(
                sf::Vector2i(mouseEvent.x, mouseEvent.y),
                canvasView
            );

            const int fromId = *interactionNodeId;
            const std::optional<int> targetId = graphRender.getNodeAt(mouseWorldPos);

            if (targetId.has_value()) {
                // Исход 1: отпустили на ДРУГОЙ вершине -> toggle ребра
                if (*targetId != fromId) {
                    if (graph.hasEdge(fromId, *targetId)) {
                        graph.removeEdge(fromId, *targetId);

                        invalidateValidation();
                    } else {
                        graph.addEdge(fromId, *targetId);

                        invalidateValidation();
                    }

                }
                // Исход 2: отпустили на той же вершине (*targetId == fromId) -> ничего не делаем (отмена)
            } else if (settings.createNodeOnEdgeDrop) {
                // Исход 3 (бонус для быстрой сборки деревьев):
                // отпустили на пустом месте -> создаём новую вершину и сразу соединяем
                const int newId = graph.addNode();
                graphRender.addNodeVisual(newId, mouseWorldPos.x, mouseWorldPos.y);
                graph.addEdge(fromId, newId);
                selectedNodeId = newId;

                invalidateValidation();
            }
        }

        interactionState = InteractionState::Idle;
        interactionNodeId = std::nullopt;
    }

}

void App::handleMouseMoved(const sf::Event::MouseMoveEvent& mouseEvent) {
    sf::Vector2f mouseWorldPos = window.mapPixelToCoords(
        sf::Vector2i(mouseEvent.x, mouseEvent.y),
        canvasView
    );

    if (interactionState == InteractionState::DraggingNode && interactionNodeId.has_value()) {
        sf::Vector2f newPos = mouseWorldPos + dragOffset;
        graphRender.setNodePosition(interactionNodeId.value(), newPos.x, newPos.y);
    }
}

void App::handleKeyPressed(const sf::Event::KeyEvent& keyEvent) {
    if (keyEvent.code == sf::Keyboard::F11 ||
        (keyEvent.code == sf::Keyboard::F && keyEvent.control && keyEvent.system)) {
        toggleMacFullscreen(window.getSystemHandle());
        return;
    }

    if ((keyEvent.code == sf::Keyboard::Delete || keyEvent.code == sf::Keyboard::BackSpace) && settings.deleteNodeWithBackSpace) {
        deleteSelectedNode();
    }

    if (keyEvent.code == sf::Keyboard::Escape && interactionState == InteractionState::CreatingEdge) {
        interactionState = InteractionState::Idle;
        interactionNodeId = std::nullopt;
    }
}


// Help Functions
void App::deleteSelectedNode() {
    if (!selectedNodeId.has_value() || mode != AppMode::GraphEdit) {
        return;
    }

    const int idToDelete = *selectedNodeId;
    deleteNode(idToDelete);
    selectedNodeId = std::nullopt;

    if (interactionNodeId == idToDelete) {
        interactionState = InteractionState::Idle;
        interactionNodeId = std::nullopt;
    }
}

void App::deleteNode(int idToDelete) {
    graph.removeNode(idToDelete);
    graphRender.removeNodeVisual(idToDelete);

    invalidateValidation();
}

void App::setSelectedNode(std::optional<int> newId) {
    if (selectedNodeId != newId) {
        selectedNodeId = newId;
        invalidateValidation();
    }
}

void App::invalidateValidation() {
    validationResult.reset();
}

void App::applyLayoutPositions(const LayoutPositions &positions) {
    for (const auto& [id, pos]: positions) {
        graphRender.setNodePosition(id, pos.x, pos.y);
    }
}

void App::applyActiveTreeLayout() {
    std::visit([this](const auto& tree) {
        using TreeType = std::decay_t<decltype(tree)>;

        if constexpr (std::is_same_v<TreeType, std::monostate>) {
            return;
        } else {
            const auto* root = tree.getRoot();
            if (!root) {
                return;
            }

            TreeLayoutConfig config;
            config.rootPosition = graphRender.getNodePosition(root->id);
            config.verticalSpacing = graphics::DEFAULT_TREE_VERTICAL_SPACING;

            if constexpr (std::is_base_of_v<math::trees::BinaryTree, TreeType>) {
                config.horizontalSpacing = graphics::DEFAULT_BINARY_TREE_HORIZONTAL_SPACING;
            } else {
                config.horizontalSpacing = graphics::DEFAULT_TREE_HORIZONTAL_SPACING;
            }

            applyLayoutPositions(computeTreeLayout(tree, config));
        }
    }, activeTree);
}

const char * App::getActiveTreeName() const {
    return std::visit([](const auto& tree) -> const char* {
        using TreeType = std::decay_t<decltype(tree)>;

        if constexpr (std::is_same_v<TreeType, math::trees::Tree>) {
            return "Tree";
        }else if constexpr (std::is_same_v<TreeType, math::trees::BinaryTree>) {
            return "Binary Tree";
        } else if constexpr (std::is_same_v<TreeType, math::trees::BinarySearchTree>) {
            return "Binary Search Tree";
        } else if constexpr (std::is_same_v<TreeType, math::trees::AVLTree>) {
            return "AVL Tree";
        } else {
            return "None";
        }
    }, activeTree);
}

void App::enterTreeMode(const math::common::IDrawableStructure *tree) {
    assert(tree && "Tree pointer cannot be null");

    mode = AppMode::TreeAlgorithm;
    interactionState = InteractionState::Idle;
    interactionNodeId = std::nullopt;
    hasPendingEmptyClick = false;

    invalidateValidation();

    graphRender.setDrawableStructure(tree);
    applyActiveTreeLayout();
}

void App::exitTreeMode() {
    std::visit([this](const auto& tree) {   //AI
        using TreeType = std::decay_t<decltype(tree)>;
        if constexpr (std::is_same_v<TreeType, std::monostate>) {
            assert(false && "exitTreeMode called without an active tree");
        } else {
            graph.rebuild(tree.getNodes(), tree.getEdges());
        }
    }, activeTree);

    graphRender.setDrawableStructure(&graph);
    activeTree = std::monostate{};
    mode = AppMode::GraphEdit;
    invalidateValidation();
}
} // namespace app
