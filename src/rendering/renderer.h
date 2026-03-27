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

	void setDungeon(const int width, const int height);
	void drawDungeon();

	void setVAO();
	void setMat4(const std::string& name, const glm::mat4& value);

private:
	int m_width;
	int m_height;
	float offsetX;
	float offsetY;

    unsigned int vao;
    unsigned int instanceVAO;


    bool generate = false;
    bool reGenerate = false;

	std::vector<TileInstance> m_tileInstances;

	Dungeon m_dungeon;
	int w = 100, h = 100;
    Shader m_shader;
};