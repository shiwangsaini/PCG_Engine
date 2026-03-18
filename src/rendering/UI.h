#pragma once

#include "headers/Camera.h"

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"


class UI
{
public:
	UI() {};
	~UI() {};

	const void init(GLFWwindow* window);
	void start();
	void end();
	void shutdown();
};