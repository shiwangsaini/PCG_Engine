#pragma once

#include <glm.hpp>
#include <gtc/matrix_transform.hpp>
#include <GLFW/glfw3.h>


class Camera
{
public:
	Camera() {}
	Camera(GLFWwindow* window, float width, float height);
	~Camera();
	void updateProjection(float width, float height);
	glm::mat4 getProjection() const { return m_projection; }
	glm::vec2 getPosition() const { return m_position; }

	void cameraMove(float deltaTime);

	glm::vec2 m_position = { 0.0f, 0.0f};
private:
	GLFWwindow* window;

	glm::mat4 m_projection;
	float m_speed = 5.0f;
};