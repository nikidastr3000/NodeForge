#import <Cocoa/Cocoa.h>

#include "app/MacWindowFix.hpp"

namespace app {

namespace {

struct MacWindowFixState {
    NSMutableArray<id>* observers = nil;
};

void syncSFMLViewSize(NSWindow* nsWindow) {
    if (!nsWindow) {
        return;
    }

    NSView* contentView = [nsWindow contentView];
    if (!contentView) {
        return;
    }

    // Ручной ресайз мышкой за край окна SFML уже обрабатывает сам по отпусканию мыши.
    if (![nsWindow inLiveResize] && ![contentView inLiveResize]) {
        [contentView viewDidEndLiveResize];
    }
}

} // namespace

MacWindowFix::~MacWindowFix() {
    detach();
}

void MacWindowFix::attach(sf::WindowHandle windowHandle) {
    detach();

    if (!windowHandle) {
        return;
    }

    NSWindow* nsWindow = (__bridge NSWindow*)windowHandle;
    if (![nsWindow isKindOfClass:[NSWindow class]]) {
        return;
    }

    auto* impl = new MacWindowFixState();
    impl->observers = [[NSMutableArray alloc] init];

    NSNotificationCenter* center = [NSNotificationCenter defaultCenter];
    __weak NSWindow* weakWindow = nsWindow;

    NSArray<NSNotificationName>* notifications = @[
        NSWindowDidResizeNotification,
        NSWindowDidEnterFullScreenNotification,
        NSWindowDidExitFullScreenNotification
    ];

    for (NSNotificationName name in notifications) {
        id token = [center addObserverForName:name
                                       object:nsWindow
                                        queue:nil
                                   usingBlock:^(NSNotification* /*note*/) {
            syncSFMLViewSize(weakWindow);
        }];
        [impl->observers addObject:token];
    }

    state = impl;
}

void MacWindowFix::detach() {
    if (!state) {
        return;
    }

    auto* impl = static_cast<MacWindowFixState*>(state);
    NSNotificationCenter* center = [NSNotificationCenter defaultCenter];

    for (id token in impl->observers) {
        [center removeObserver:token];
    }

    impl->observers = nil;
    delete impl;
    state = nullptr;
}

void toggleMacFullscreen(sf::WindowHandle windowHandle) {
    if (!windowHandle) {
        return;
    }

    NSWindow* nsWindow = (__bridge NSWindow*)windowHandle;
    if ([nsWindow isKindOfClass:[NSWindow class]]) {
        [nsWindow toggleFullScreen:nil];
    }
}

} // namespace app
