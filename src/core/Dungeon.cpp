#include "Dungeon.h"

#include <random>
#include <iostream>
#include "BSPNode.h"

Dungeon::Dungeon(const int width, const int height, const uint16_t depth) : m_width(width), m_height(height)
{
	m_map = Map(width, height);
	m_map.generate(depth);
}

Tile Dungeon::get(int x, int y) const
{
	//return m_tiles[y * m_width + x];
	return m_map.grid[y][x];
}


void Dungeon::set(int x, int y, Tile tile) {
	m_tiles[y * m_width + x] = tile;
}
