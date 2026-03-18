#pragma once

#include <vector>

#include "shaders.h"
#include "UI.h"
#include "core/Dungeon.h"
#include "headers/Camera.h"

class Renderer
{
public:
    Renderer(GLFWwindow* window,int width, int height);
    ~Renderer();

	void render(Dungeon& dungeon);
	void draw(Dungeon& dungeon);

	void setMat4(const std::string& name, const glm::mat4& value);

private:
	int m_width;
	int m_height;
	float offsetX;
	float offsetY;

    unsigned int vao;

    bool generate = false;
    bool reGenerate = false;

	std::vector<TileInstance> m_tileInstances;

    Shader m_shader;
};