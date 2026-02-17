#include "game_object.h"
#include "physics.h"
#include "world.h"
#include "fsm.h"
#include "action.h"

GameObject::GameObject(const Vec<float> &position, const Vec<int> &size, World &world, Physics initial_physics, FSM* fsm, Color color)
    : size{size}, physics{initial_physics}, fsm{fsm}, color{color}  {
        physics.position = position;
        physics.acceleration.y = physics.gravity;
        fsm->current_state->on_enter(world, *this);
    }

GameObject::~GameObject() {
    delete fsm;
}

void GameObject::input(World& world) {
    const bool *key_states = SDL_GetKeyboardState(NULL);

    ActionType action_type = ActionType::None;

    // if (key_states[SDL_SCANCODE_A]) {
    //     physics.acceleration.x += -physics.walk_acceleration;
    // }
    // if (key_states[SDL_SCANCODE_D]) {
    //     physics.acceleration.x += physics.walk_acceleration;
    // }
    if (key_states[SDL_SCANCODE_SPACE]) {
        action_type = ActionType::Jump;
    }
    Action* action = fsm->current_state->input(world, *this, action_type);
    if (action != nullptr) {
        action->perform(world, *this);
        delete action;
    }
}

void GameObject::update(World& world, float dt) {
    // currently only updating GameObject
    auto position = physics.position;
    auto velocity = physics.velocity;
    auto acceleration = physics.acceleration;

    velocity += 0.5f * acceleration * dt;
    position += velocity * dt;
    velocity += 0.5f * acceleration * dt;
    velocity.x *= physics.damping;

    velocity.x = std::clamp(velocity.x, -physics.terminal_velocity, physics.terminal_velocity);
    velocity.y = std::clamp(velocity.y, -physics.terminal_velocity, physics.terminal_velocity);

    // check for x collisions
    Vec<float> future{position.x, position.y};
    if (world.collides(future)) {
        physics.velocity.x = 0;
        physics.acceleration.x = 0;
    } else {
        physics.position.x = position.x;
        physics.velocity.x = velocity.x;
        physics.acceleration.x = acceleration.x;
    }

    // check for y collisions
    future.x = physics.position.x;
    future.y = position.y;
    if (world.collides(future)) {
        physics.velocity.y = 0;
        physics.acceleration.y = physics.gravity;
    } else {
        physics.position.y = position.y;
        physics.velocity.y = velocity.y;
        physics.acceleration.y = acceleration.y;
    }
}

std::pair<Vec<float>, Color> GameObject::get_sprite() const {
    return {physics.position, color};
}
