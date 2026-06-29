#include "Window.h"
#include <glad/glad.h>

Window::Window(const std::string& title, int width, int height, bool fullscreen) {
    if (!glfwInit()) {
        glfwWin = nullptr;
        return;
    }
    glfwWin = glfwCreateWindow(width, height, title.c_str(), fullscreen ? glfwGetPrimaryMonitor() : nullptr, nullptr);
    if (glfwWin) {
        glfwMakeContextCurrent(glfwWin);
        //glewExperimental = GL_TRUE;
        //glewInit();
        gladLoadGL();
    }
    if (!gladLoadGL()) {
        // Error: GLAD failed to initialize!
    }
}

Window::~Window() {
    if (glfwWin) {
        glfwDestroyWindow(glfwWin);
        glfwTerminate();
    }
}

// Added SwapBuffers function implementation
void Window::SwapBuffers() const {
    glfwSwapBuffers(glfwWin);
}
