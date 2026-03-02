/*
    Window class handles window creation  
*/

#pragma once

#include <glad/gl.h>
#include <GLFW/glfw3.h>


class Window
{
public:
    Window();
    ~Window();

private:

    bool init();

    GLFWwindow* m_window;
};