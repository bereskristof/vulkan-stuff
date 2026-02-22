#pragma once

#include <vector>
#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

using namespace std;

namespace WindowSystem {
    extern GLFWwindow *window;

    void init();

    // Query the required Vulkan extensions by the window system.
    vector<const char *> queryVkExtensions(void);

    // Returns `true` if the main loop should stop.
    bool shouldClose();

    // `glfwPollEvents()`.
    void pollEvents();

    void deinit();
}  // namespace WindowSystem
