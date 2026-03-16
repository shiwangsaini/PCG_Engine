#pragma once
#include <iostream>
#include <vector>

#include "Tile.h"
#include "BSPNode.h"

//  Map — Holds the grid and runs the BSP generation
class Map {
public:

    // The dungeon grid — stored on heap so any size works
    std::vector<std::vector<Tile>> grid;

    // The root BSP node covering the whole map
    BSPNode root;
	int m_width;
	int m_height;

    // Constructor — fill grid with walls, set up root node
    Map(int w, int h);

    //  generate() — Run BSP in 4 simple steps
    void generate(int depth = 5);

    //  print() — Show the dungeon in the console
    void print() const;

private:

    //  splitNode() — Recursively split until depth reaches 0
    void splitNode(BSPNode* node, int depth);
    //  carveRooms() — Paint '.' floor tiles onto the grid
    void carveRooms(BSPNode* node);
    //  connectRooms() — Draw corridors between sibling rooms
    void connectRooms(BSPNode* node);
    //  carveCorridor() — Draw an L-shaped path between 2 
    void carveCorridor(int x1, int y1, int x2, int y2);
    
};
