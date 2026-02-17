#include "world.h"
#include "game_object.h"
#include "vec.h"
#include "physics.h"
#include <algorithm>

World::World(int width, int height)
    : tileMap{width, height} {}

World::~World() = default;


void World::add_platform(float x, float y, float width, float height) {
    for (int i = 0; i < height; ++i) {
        for (int j = 0; j < width; ++j) {
            tileMap(x+j, y+i) = Tile::Platform;
        }
    }
}

bool World::collides(const Vec<float> &position) const {
    int x = std::floor(position.x);
    int y = std::floor(position.y);

    return tileMap(x, y) == Tile::Platform;
}


GameObject* World::create_player() {
    Physics physics = Physics();
    player = std::make_unique<GameObject>(Vec<float>{10, 5}, Vec<int>{1, 1}, *this, physics);
    return player.get();
}

void World::move_to(Vec<float>& position, const Vec<int>& size, Vec<float>& velocity) {
    if (velocity.y != 0.0f) {
        if (velocity.y > 0) {
            float top = position.y + size.y;

            Vec<float> top_left = {position.x,top};
            Vec<float> top_right = {position.x + size.x - 0.001f,top};

            if (collides(top_left) || collides(top_right)) {
                position.y = std::floor(top) - size.y;
                velocity.y = 0;
            }
        } else {
            float bottom = position.y;

            Vec<float> bottom_left = {position.x,bottom};
            Vec<float> bottom_right = {position.x + size.x - 0.001f,bottom};

            if (collides(bottom_left) || collides(bottom_right)) {
                position.y = std::floor(bottom) + 1.0f;
                velocity.y = 0;
            }
        }
    }

    if (velocity.x != 0.0f) {
        if (velocity.x > 0) {
            float right = position.x + size.x;

            Vec<float> top_right = {right, position.y + size.y - 0.001f};
            Vec<float> bottom_right = {right, position.y};

            if (collides(top_right) || collides(bottom_right)) {
                position.x = std::floor(right) - size.x;
                velocity.x = 0;
            }
        } else {
            float left = position.x;

            Vec<float> top_left = {left,position.y + size.y - 0.001f};
            Vec<float> bottom_left = {left, position.y};

            if (collides(top_left) || collides(bottom_left)) {
                position.x = std::floor(left) + 1.0f;
                velocity.x = 0;
            }
        }
    }

    Vec<float> corners[4] = {
        {position.x, position.y},
        {position.x + size.x - 0.001f, position.y},
        {position.x, position.y + size.y - 0.001f},
        {position.x + size.x - 0.001f, position.y + size.y - 0.001f}
    };

    for (const auto& corner : corners) {
        if (collides(corner)) {

            float tile_x = std::floor(corner.x);
            float tile_y = std::floor(corner.y);

            float dx = (position.x + size.x) - tile_x;
            float dy = (position.y + size.y) - tile_y;

            if (std::abs(dx) < std::abs(dy)) {
                position.x -= dx;
                velocity.x = 0;
            } else {
                position.y -= dy;
                velocity.y = 0;
            }
        }
    }
}


void World::update(float dt) {
    auto& physics = player->physics;

    Vec<float> position = physics.position;
    Vec<float> velocity = physics.velocity;
    Vec<float> acceleration = physics.acceleration;

    velocity += 0.5f * acceleration * dt;
    position += velocity * dt;
    velocity += 0.5f * acceleration * dt;

    velocity.x *= physics.damping;

    velocity.x = std::clamp(velocity.x, -physics.terminal_velocity, physics.terminal_velocity);
    velocity.y = std::clamp(velocity.y, -physics.terminal_velocity, physics.terminal_velocity);

    Vec<float> future_position_x{position.x, physics.position.y};
    Vec<float> future_velocity_x{velocity.x, 0.0f};
    move_to(future_position_x, player->size, future_velocity_x);

    position.x = future_position_x.x;
    velocity.x = future_velocity_x.x;

    Vec<float> future_position_y{position.x, position.y};
    Vec<float> future_velocity_y{0.0f, velocity.y};

    move_to(future_position_y, player->size, future_velocity_y);

    position.y = future_position_y.y;
    velocity.y = future_velocity_y.y;

    physics.position = position;
    physics.velocity = velocity;
    physics.acceleration.x = 0.0f;
    physics.acceleration.y = physics.gravity;
}