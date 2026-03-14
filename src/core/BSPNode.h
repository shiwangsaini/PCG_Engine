#pragma once
#include <memory>    // for unique_ptr
#include <cstdlib>   // for rand()
#include "Room.h"

//  BSPNode — One partition of the dungeon map
//
//  Each node is a rectangle that can either:
//    - Split into two children (left + right)
//    - Stay as a leaf and hold one room
struct BSPNode {

    // The region this node covers
    int x, y, w, h;

    // Minimum sizes — tweak these to change dungeon feel
    int m_minSize = 50;   // Smallest a partition can be
    int m_minRoom = 5;   // Smallest a room can be

    // The room inside this node (only used if leaf)
    Room room;
    bool hasRoom = false;

    // Children — null means this node hasn't been split yet
    std::unique_ptr<BSPNode> left;
    std::unique_ptr<BSPNode> right;

    // Constructor
    BSPNode(int x, int y, int w, int h, int minSize, int minRoom) : x(x), y(y), w(w), h(h), m_minSize(minSize), m_minRoom(minRoom) {}

    // Is this a leaf? (no children = not split yet)
    bool isLeaf() const { return left == nullptr && right == nullptr; } 

    //  split() — Divide this node into two children
    //  Returns true if split worked, false if too small
    bool split();
    void placeRooms();      //  placeRooms() — Put a random room inside each leaf node
    BSPNode* getRoom();
};
