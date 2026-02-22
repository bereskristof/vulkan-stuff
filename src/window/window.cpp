#include "window.hpp"
#include <GLFW/glfw3.h>
#include <project/project.hpp>
#include <stdexcept>
#include <vector>

using namespace std;

namespace WindowSystem {
    GLFWwindow *window = nullptr;

    void init() {
        if (glfwInit() != GLFW_TRUE) {
            throw runtime_error("GLFW failed to initialize!");
        }
        glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
        glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
        window = glfwCreateWindow(Project::screen_size.x, Project::screen_size.y, Project::name.c_str(), nullptr, nullptr);
        if (window == nullptr) {
            throw runtime_error("GLFW failed to create a window!");
        }
    }

    vector<const char *> queryVkExtensions(void) {
        uint32_t extension_count = 0;
        const char **p_extensions = glfwGetRequiredInstanceExtensions(&extension_count);
        auto extensions = vector<const char *>(p_extensions, p_extensions + extension_count);
        return extensions;
    }

    bool shouldClose() {
        return glfwWindowShouldClose(window);
    }

    void pollEvents() {
        glfwPollEvents();
    }

    void deinit() {
        if (window != nullptr) {
            glfwDestroyWindow(window);
        }
        glfwTerminate();
    }
}  // namespace WindowSystem
