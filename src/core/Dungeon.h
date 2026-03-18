#pragma once

#include <vector>

#include "Map.h"
#include "Tile.h"

class Dungeon {
public:
    Dungeon() {}
    Dungeon(const int width, const int height);

    Tile get(int x, int y) const;
    //void set(int x, int y, Tile tile);

	int getWidth() const { return m_width; }
	int getHeight() const { return m_height; }

    void regenerate() {
        m_map.generate(10);
	}

    float m_tilesize = 10.0f;
    int m_width = 0;
    int m_height = 0;
    Map m_map = {m_width, m_height};

private:
};