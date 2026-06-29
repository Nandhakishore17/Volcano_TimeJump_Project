#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <string>


class OGLRenderer;
class Window {
public:
    Window(const std::string& title, int width, int height, bool fullscreen);
    ~Window();
    bool HasInitialised() const { return glfwWin != nullptr; }
    bool UpdateWindow() const { glfwPollEvents(); return !glfwWindowShouldClose(glfwWin); }
    void SwapBuffers() const; // <-- Added for Renderer

    void LockMouseToWindow(bool /*unused*/) const {}
    void ShowOSPointer(bool /*unused*/) const {}
    
    OGLRenderer* renderer;
    void SetRenderer(OGLRenderer* renderer) { this->renderer = renderer; }
    
    HWND hwnd; // Windows handle (from windows.h)
    HWND GetHandle() const { return hwnd; }


    static Window* GetKeyboard() { return nullptr; }
    bool KeyDown(int key) const { return glfwGetKey(glfwWin, key) == GLFW_PRESS; }

    struct Timer {
        float GetTimeDeltaSeconds() { return 0.016f; }
    };
    Timer* GetTimer() const { return new Timer(); }

    GLFWwindow* glfwWin;
};

#define KEYBOARD_ESCAPE GLFW_KEY_ESCAPE
