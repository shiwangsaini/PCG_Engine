#pragma once

//  Room.h — Holds the position and size of a room

struct Room {
    int x, y;   // Top-left corner
    int w, h;   // Width and height

    // Get center of the room (used for corridors)
    int centerX() const { return x + w / 2; }
    int centerY() const { return y + h / 2; }
};
