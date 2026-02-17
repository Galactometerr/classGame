#pragma once
#include <vector>

enum class Tile{ Open, Platform};

class TileMap {
public:
    TileMap(int width, int height);

    // access tiles
    const Tile& operator()(int x, int y) const;
    Tile& operator()(int x, int y);
    const int width;
    const int height;
private:
    std::vector<Tile> tiles;

    void check_bounds(int x, int y) const;
};
