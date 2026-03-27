#include "Window.h"

#include <iostream>



Window::Window(uint16_t width, uint16_t height)
{
    if (!init(width, height)) {
        std::cout << "failed display!!" << std::endl;
    }
}

Window::~Window()
{
    m_ui.shutdown();
    glfwTerminate();
}


// initialize window 
bool Window::init(const uint16_t width, const uint16_t height)
{
    if (!glfwInit())
        return false;

    m_window = glfwCreateWindow(width, height, "PCG_Engine", NULL, NULL);
    if (!m_window)
    {
        glfwTerminate();
        return false;
    }

    glfwMakeContextCurrent(m_window);

    if (!gladLoadGL(glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD\n";
    }

	m_ui.init(m_window);
	camera = Camera(m_window, width, height);

	Renderer renderer(m_window,width, height);
    renderer.setMat4("u_Projection", camera.getProjection());
	renderer.setDungeon(200, 200);

    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    while (!glfwWindowShouldClose(m_window))
    {
        glfwPollEvents();

		m_ui.start();

		camera.cameraMove(0.016f);

        renderer.drawDungeon();

		m_ui.end();

        glfwSwapBuffers(m_window);
    }

    return true;
}

