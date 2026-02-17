#pragma once
#include <memory>
#include "game_object.h"
#include "tileMap.h"
#include "vec.h"

class GameObject;

class World {
public:
    World(int width, int height);
    ~World();

    void add_platform(float x, float y, float w, float h);
    bool collides(const Vec<float>& position) const;
    GameObject* create_player();
    void update(float dt);
    void move_to(Vec<float>& position, const Vec<int>& size, Vec<float>& velocity);

    TileMap tileMap;
private:
    std::unique_ptr<GameObject> player;
};