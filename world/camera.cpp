#include "camera.h"
#include "graphics.h"
#include "physics.h"
#include "SDL3/SDL_scancode.h"

Camera::Camera(Graphics &graphics, float tileSize, Physics physics)
    :graphics{graphics}, tileSize{tileSize} {
    physics.position = location;
    physics.velocity = velocity;
    physics.acceleration = acceleration;
    calculate_visible_tiles();
}

void Camera::calculate_visible_tiles() {
    Vec<int> numTiles = Vec{graphics.width, graphics.height} / (2 * static_cast<int>(tileSize)) + Vec{1, 1};
    Vec<int> center{static_cast<int>(location.x), static_cast<int>(location.y)};
    visible_max = center + numTiles;
    visible_min = center - numTiles;
}

Vec<float> Camera::world_to_screen(const Vec<float>& world_position) const {
    // world coords (pos y is up) -> screen coords (pos y is down)
    Vec<float> pixel = (world_position - location) * static_cast<float>(tileSize);

    // shift to center
    pixel += Vec<float>{graphics.width / 2.0f, graphics.height / 2.0f};

    // flip y
    pixel.y = graphics.height - pixel.y;

    return pixel;
}

void Camera::handle_input() {
    const bool* key_states = SDL_GetKeyboardState(NULL);
    if (key_states[SDL_SCANCODE_G]) {
        grid_toggle.flip();
    }
}

void Camera::update(const Vec<float> &new_location, float dt) {
    goal = new_location;
    acceleration = (goal - location) * 10.0f;

    velocity += 0.5f * acceleration * dt;
    location += velocity * dt;
    velocity += 0.5f * acceleration * dt;
    velocity *= {physics.damping, physics.damping};

    calculate_visible_tiles();
}

void Camera::set_location(const Vec<float> &new_location) {
    location = new_location;
    calculate_visible_tiles();
}


void Camera::render(const Vec<float> &position, const Color &color, bool filled) const {
    Vec<float> pixel = world_to_screen(position);
    pixel -= Vec{tileSize/2, tileSize/2}; // center on tile
    SDL_FRect rect{pixel.x, pixel.y, tileSize, tileSize};
    graphics.draw(rect, color, filled);
}

void Camera::render(const TileMap& tileMap) const {
    int xmin = std::max(0, visible_min.x);
    int ymin = std::max(0, visible_min.y);
    int xmax = std::min(tileMap.width - 1, visible_max.x);
    int ymax = std::min(tileMap.height - 1, visible_max.y);

    // draw tiles
    for (int y = ymin; y <= ymax; y++) {
        for (int x = xmin; x <= xmax; x++) {
            const Tile& tile = tileMap(x, y);
            Vec<float> position{static_cast<float>(x), static_cast<float>(y)};

            if (tile == Tile::Platform) {
                render(position, {0, 255, 0, 255});
            } else {
                render(position, {0, 127, 127, 255});
            }
            if (grid_toggle.on) {
                render(position, {0, 0, 0, 0}, false);
            }
        }
    }
}