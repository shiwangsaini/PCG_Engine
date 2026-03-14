#include "Map.h"

Map::Map(int w, int h) : root(0, 0, w, h), m_width(w), m_height(h) {
    grid.assign(m_height, std::vector<Tile>(m_width, Tile::Empty));
}

void Map::generate(int depth)
{
    splitNode(&root, depth);   // Step 1: Split into partitions
    root.placeRooms();         // Step 2: Place rooms in leaves
    carveRooms(&root);         // Step 3: Carve rooms into grid
    connectRooms(&root);       // Step 4: Draw corridors
}

void Map::print() const
{
    for (int y = 0; y < m_height; y++) {
        for (int x = 0; x < m_width; x++)
            std::cout << int(grid[y][x]);
        std::cout << '\n';
    }
    std::cout << "\n  '#' = Wall   '.' = Room   '+' = Corridor\n\n";
}

void Map::splitNode(BSPNode* node, int depth)
{
    if (depth == 0)      return;
    if (!node->isLeaf()) return;

    if (node->split()) {
        splitNode(node->left.get(), depth - 1);
        splitNode(node->right.get(), depth - 1);
    }
}

void Map::carveRooms(BSPNode* node)
{
    if (!node) return;

    if (node->hasRoom) {
        Room& r = node->room;
        for (int y = r.y; y < r.y + r.h; y++)
            for (int x = r.x; x < r.x + r.w; x++)
                grid[y][x] = Tile::Floor;
    }

    carveRooms(node->left.get());
    carveRooms(node->right.get());
}

void Map::connectRooms(BSPNode* node)
{
    if (!node || node->isLeaf()) return;

    // Recurse into children first
    connectRooms(node->left.get());
    connectRooms(node->right.get());

    // Get one room from each side
    BSPNode* leftRoom = node->left->getRoom();
    BSPNode* rightRoom = node->right->getRoom();

    if (leftRoom && rightRoom)
        carveCorridor(
            leftRoom->room.centerX(), leftRoom->room.centerY(),
            rightRoom->room.centerX(), rightRoom->room.centerY()
        );
}

void Map::carveCorridor(int x1, int y1, int x2, int y2)
{
    // Horizontal stretch first
    int startX = (x1 < x2) ? x1 : x2;
    int endX = (x1 < x2) ? x2 : x1;
    for (int x = startX; x <= endX; x++)
        if (grid[y1][x] == Tile::Empty) grid[y1][x] = Tile::Hall;

    // Then vertical stretch
    int startY = (y1 < y2) ? y1 : y2;
    int endY = (y1 < y2) ? y2 : y1;
    for (int y = startY; y <= endY; y++)
        if (grid[y][x2] == Tile::Empty) grid[y][x2] = Tile::Hall;
}
