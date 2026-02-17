#pragma once
#include "physics.h"
#include "tileMap.h"
#include "toggle.h"
#include "vec.h"

class Graphics;
class Color;
class Camera {
public:
    Camera(Graphics& graphics, float tileSize, Physics physics);

    void handle_input();
    void update(const Vec<float>& new_location, float dt);
    Vec<float> world_to_screen(const Vec<float>& world_position) const;
    void set_location(const Vec<float>& new_location);

    void render(const Vec<float>& position, const Color& color, bool filled=true) const;
    void render(const TileMap& tileMap) const;
private:
    Graphics& graphics;
    float tileSize;
    Vec<float> location;
    Toggle grid_toggle;
    Physics physics;

    void calculate_visible_tiles();
    Vec<int> visible_min, visible_max;
    Vec<float> goal, velocity, acceleration;;
};
