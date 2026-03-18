#pragma once

#include <glm.hpp>

enum class Tile
{
	Empty, Wall, Floor, Hall
};

struct TileInstance
{
	glm::vec2 pos;
	Tile type;
};