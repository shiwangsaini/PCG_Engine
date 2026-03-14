#pragma once

#include <vector>

#include "Map.h"
#include "Tile.h"

class Dungeon {
public:
    Dungeon() {}
    Dungeon(const int width, const int height, const uint16_t depth);

    Tile get(int x, int y) const;
    void set(int x, int y, Tile tile);

	int getWidth() const { return m_width; }
	int getHeight() const { return m_height; }

    float m_tilesize = 2.0;
    int m_width;
    int m_height;
    Map m_map = {m_width, m_height};

private:
    std::vector<Tile> m_tiles;
};