#pragma once

#include <SFML/Window/WindowHandle.hpp>

namespace app {

// Обходит баг SFML 2.6.2 на macOS: SFOpenGLView отправляет sf::Event::Resized
// только при ручном перетаскивании границы окна (viewDidEndLiveResize), но не при
// нативном Full Screen, Fill, Tile или Zoom через зелёную кнопку окна.
class MacWindowFix {
public:
    MacWindowFix() = default;
    ~MacWindowFix();

    MacWindowFix(const MacWindowFix&) = delete;
    MacWindowFix& operator=(const MacWindowFix&) = delete;

    void attach(sf::WindowHandle windowHandle);
    void detach();

private:
    void* state = nullptr;
};

// Переключает нативный полноэкранный режим окна на macOS без пересоздания OpenGL-контекста.
void toggleMacFullscreen(sf::WindowHandle windowHandle);

#ifndef __APPLE__
inline MacWindowFix::~MacWindowFix() = default;
inline void MacWindowFix::attach(sf::WindowHandle) {}
inline void MacWindowFix::detach() {}
inline void toggleMacFullscreen(sf::WindowHandle) {}
#endif

} // namespace app
