#pragma once

#include <vector>

#include <glm.hpp>
#include <gtc/matrix_transform.hpp>

#include "shaders.h"

#include "UI.h"

#include "core/Dungeon.h"

class Renderer
{
public:
    Renderer(GLFWwindow* window,int width, int height);
    ~Renderer();

	void render(Dungeon& dungeon);
	void draw(Dungeon& dungeon);

	glm::mat4 m_projection;

private:
	int m_width;
	int m_height;
	float offsetX;
	float offsetY;


    unsigned int vao;

    bool generate = false;
    bool reGenerate = false;

    Shader shader;
};