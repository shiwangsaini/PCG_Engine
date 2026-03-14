#include "BSPNode.h"


bool BSPNode::split()
{
    // Don't split if already split
    if (!isLeaf()) return false;

    // Decide: split horizontally or vertically?
    // Wide → vertical split | Tall → horizontal split
    bool horizontal = (rand() % 2 == 0);
    if (w > h) horizontal = false;  // wide  → cut left/right
    if (h > w) horizontal = true;   // tall  → cut top/bottom

    // How big can the first half be?
    int maxSplit = (horizontal ? h : w) - m_minSize;

    // Too small to split?
    if (maxSplit <= m_minSize) return false;

    // Pick a random split point
    int splitAt = m_minSize + rand() % (maxSplit - m_minSize + 1);

    // Create two children based on split direction
    if (horizontal) {
        left = std::make_unique<BSPNode>(x, y, w, splitAt);
        right = std::make_unique<BSPNode>(x, y + splitAt, w, h - splitAt);
    }
    else {
        left = std::make_unique<BSPNode>(x, y, splitAt, h);
        right = std::make_unique<BSPNode>(x + splitAt, y, w - splitAt, h);
    }

    return true;
}


void BSPNode::placeRooms()
{
    if (!isLeaf()) {
        // Not a leaf — let children place rooms
        if (left)  left->placeRooms();
        if (right) right->placeRooms();
        return;
    }

    // Pick random room size (must fit inside this partition)
    int rw = m_minRoom+ rand() % (w - m_minRoom - 1);
    int rh = m_minRoom + rand() % (h - m_minRoom - 1);

    // Pick random position with 1-tile padding
    int rx = x + 1 + rand() % (w - rw - 1);
    int ry = y + 1 + rand() % (h - rh - 1);

    room = { rx, ry, rw, rh };
    hasRoom = true;
}
//  getRoom() — Find any room in this subtree
//  Used when drawing corridors between siblings
BSPNode* BSPNode::getRoom()
{
    if (isLeaf()) return hasRoom ? this : nullptr;

    BSPNode* found = nullptr;
    if (left)  found = left->getRoom();
    if (!found && right) found = right->getRoom();
    return found;
}
