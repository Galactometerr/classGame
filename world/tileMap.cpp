#include "tileMap.h"
#include <stdexcept>
#include <sstream>

TileMap::TileMap(int width, int height)
    : width{width}, height{height}, tiles(width * height) {
    if (width <= 0 || height <= 0) {
        throw std::runtime_error("All fields must be positive.");
    }

    // fill map with open tiles
    std::fill(std::begin(tiles), std::end(tiles), Tile::Open);
}

void TileMap::check_bounds(int x, int y) const {
    if (x >= width || x < 0 || y >= height || y < 0) {
        std::stringstream ss;
        ss << "(" << x << ", " << y << ") is not within bounds. (";
        ss << width << ", " << height << ")";
        throw std::runtime_error(ss.str());
    }
}

const Tile& TileMap::operator()(int x, int y) const {
    check_bounds(x, y);
    return tiles.at(y * width + x);
}

Tile& TileMap::operator()(int x, int y) {
    check_bounds(x, y);
    return tiles.at(y * width + x);
}