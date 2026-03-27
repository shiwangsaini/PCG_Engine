#include "Camera.h"

#include <iostream>

Camera::Camera(GLFWwindow* window, float width, float height) : window(window)
{
	updateProjection(width, height);
}

Camera::~Camera()
{
}

void Camera::updateProjection(float width, float height)
{
    m_projection = glm::ortho(-(float)width / 2, (float)width / 2, -(float)height / 2, (float)height / 2);
}

void Camera::cameraMove(float deltaTime)
{
    float velocity = m_speed * deltaTime;

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        m_position.y += velocity;

    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        m_position.y -= velocity;

    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        m_position.x -= velocity;

    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        m_position.x += velocity;

   // std::cout << m_position.x << " " << m_position.y << std::endl;
}
