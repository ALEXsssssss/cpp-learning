#include <cassert>
#include <functional>
#include <iostream>
#include <memory>
#include <string>

struct Screen {
    unsigned session = 0;
    std::string route = "none";
};

// Single-threaded: a copied callback represents an already queued event.
using Callback = std::function<void()>;
Callback subscribe(std::weak_ptr<Screen> weak, unsigned id,
                   std::string route, bool checkSession) {
    return [weak, id, route, checkSession] {
        auto screen = weak.lock();
        if (!screen) {
            std::cout << "drop: screen destroyed\n";
            return;
        }
        if (checkSession && id != screen->session) {
            std::cout << "drop: stale session\n";
            return;
        }
        screen->route = route;
        std::cout << "apply: " << route << '\n';
    };
}

void replay(bool checkSession) {
    auto screen = std::make_shared<Screen>();
    Callback listener = subscribe(screen, ++screen->session, "A", checkSession);
    auto queued = listener;
    listener = {}; // unregister; queued copy still exists
    ++screen->session; // invalidate immediately on disconnect
    listener = subscribe(screen, screen->session, "B", checkSession);
    listener();
    queued();
    std::cout << "final: " << screen->route << '\n';
    assert(screen->route == (checkSession ? "B" : "A"));
}

int main() {
    std::cout << "[1] weak only\n";
    replay(false);
    std::cout << "[2] weak + session\n";
    replay(true);
    std::cout << "[3] screen closed\n";
    auto screen = std::make_shared<Screen>();
    std::weak_ptr<Screen> observer = screen;
    auto queued = subscribe(screen, 0, "A", true);
    screen.reset();
    assert(observer.expired());
    queued();
}
