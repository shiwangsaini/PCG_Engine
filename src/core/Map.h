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

    BSPNode root;               // The root BSP node covering the whole map
	int m_width;
	int m_height;

    // Constructor — fill grid with walls, set up root node
    Map(int w, int h);

    void generate(int depth = 5);   //  generate() — Run BSP in 4 simple steps
    void print() const;             //  print() — Show the dungeon in the console

private:
    
    void splitNode(BSPNode* node, int depth);       //  splitNode() — Recursively split until depth reaches 0
    void carveRooms(BSPNode* node);                 //  carveRooms() — Paint '.' floor tiles onto the grid
    void connectRooms(BSPNode* node);               //  connectRooms() — Draw corridors between sibling rooms
    void carveCorridor(int x1, int y1, int x2, int y2); //  carveCorridor() — Draw an L-shaped path between 2 
    
};
