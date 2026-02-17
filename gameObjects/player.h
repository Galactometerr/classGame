#pragma once
#include <utility>
#include <SDL3/SDL.h>
#include "graphics.h"
#include "vec.h"

class World;

class Player {
public:
    Player(const Vec<float>& position, const Vec<float>& size);
    void handle_input();
    void update(World& world);
    std::pair<Vec<float>, Color> get_sprite() const;

    // data
    Vec<float> position;
    Vec<float> size;
    Vec<float> velocity;
    Vec<float> acceleration;
};