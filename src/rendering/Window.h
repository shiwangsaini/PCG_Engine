/*
    Window class handles window creation  
*/

#pragma once

#include "renderer.h"

class Window
{
public:
    Window(uint16_t width, uint16_t height);
    ~Window();

private:

    bool init(const uint16_t width, const uint16_t height);

    GLFWwindow* m_window;
	UI m_ui;
	Camera camera;
};