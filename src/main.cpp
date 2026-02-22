#include <cstdlib>
#include "render/render.hpp"
#include "window/window.hpp"

void init();
void loop();
void cleanup();

int main() {
    init();
    loop();

    return EXIT_SUCCESS;
}

void init() {
    WindowSystem::init();
    RenderSystem::init();
}

void loop() {
    while (!WindowSystem::shouldClose()) {
        WindowSystem::pollEvents();
    }
}

void cleanup() {
    RenderSystem::deinit();
    WindowSystem::deinit();
}
