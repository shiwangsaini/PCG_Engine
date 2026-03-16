#pragma once
#include <memory>    // for unique_ptr
#include <cstdlib>   // for rand()
#include "Room.h"

// Minimum sizes — tweak these to change dungeon feel
const int MIN_SIZE = 20;   // Smallest a partition can be
const int MIN_ROOM = 5;   // Smallest a room can be

//  BSPNode — One partition of the dungeon map
//
//  Each node is a rectangle that can either:
//    - Split into two children (left + right)
//    - Stay as a leaf and hold one room
struct BSPNode {

    // The region this node covers
    int x, y, w, h;

    // The room inside this node (only used if leaf)
    Room room;
    bool hasRoom = false;

    // Children — null means this node hasn't been split yet
    std::unique_ptr<BSPNode> left;
    std::unique_ptr<BSPNode> right;

    // Constructor
    BSPNode(int x, int y, int w, int h) : x(x), y(y), w(w), h(h) {}

    // Is this a leaf? (no children = not split yet)
    bool isLeaf() const { return left == nullptr && right == nullptr; }

    //  split() — Divide this node into two children
    //  Returns true if split worked, false if too small
    bool split();
    //  placeRooms() — Put a random room inside each leaf node
    void placeRooms();
    BSPNode* getRoom();
};
