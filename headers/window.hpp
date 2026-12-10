#pragma once
#include <string>
#include <GLFW/glfw3.h>
class Window{
  public:
    std::string title;
    int width, height;
    Window(int width, int hegiht, const std::string& title);
    bool ShouldClose();
    GLFWwindow* GetHandle();
    void Init();
    void PollEvents();
    void Destroy();// important
  private:
    GLFWwindow* window;
};
