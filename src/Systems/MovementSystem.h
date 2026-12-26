# pragma once

#include "../Components/InputComponent.h"
#include "../Components/RigidBodyComponent.h"
#include "../Components/TransformComponent.h"
#include "../Components/SettingsComponent.h"
#include "../Components/PlayerComponent.h"
#include "../ECS/EntityManager.h"
#include "SDL_keycode.h"
#include "../Events/ActionEvent.h"

class MovementSystem: public System {
public:
    MovementSystem() {
        RequireComponent<TransformComponent>();
        RequireComponent<RigidBodyComponent>();
    }

    void Subscribe(std::unique_ptr<EventBus>& eventBus) {
        eventBus->Subscribe<ActionEvent>(this, &MovementSystem::onMove);
    }

    static bool Matches(const Binding& b, SDL_KeyCode key) {
        auto* k = std::get_if<KeyInput>(&b);
        return k && k->key == key;
    }

    // TODO: velocity up down left right should come from rigid body and not keyboard component.
    void onMove(ActionEvent &ae) {
        if (!ae.pressed) return;

        for (auto entity: GetSystemEntities()) {
            auto& input = entity.GetComponent<InputComponent>();
            auto& sprite = entity.GetComponent<SpriteComponent>();
            auto& rigidBody = entity.GetComponent<RigidBodyComponent>();

            // applies movement vectors
            auto move = [&](Action action, glm::vec2 velocity, glm::vec2 direction, int row) {
                input.heldActions.insert(action);
                rigidBody.velocity=velocity;
                rigidBody.direction=direction;
                sprite.srcRect.y = sprite.height * row;
            };

            switch (ae.action) {
                case Action::MoveUp: move(ae.action, rigidBody.upVeolcity, {0, -1}, 0); break;
                case Action::MoveRight: move(ae.action, rigidBody.rightVeolcity, {1, 0}, 1); break;
                case Action::MoveDown: move(ae.action, rigidBody.downVeolcity, {0, 1}, 2); break;
                case Action::MoveLeft: move(ae.action, rigidBody.leftVeolcity, {-1, 0}, 3); break;
                default: break;
            }
        }
    }

    void Update(double deltaTime) {
        for (auto entity: GetSystemEntities()) {
            auto& transform = entity.GetComponent<TransformComponent>();
            auto& input = entity.GetComponent<InputComponent>();
            auto& rigidBody = entity.GetComponent<RigidBodyComponent>();

            glm::vec2 direction(0.0, 0.0);

            if (entity.HasComponent<PlayerComponent>()) {
                if (input.heldActions.count(Action::MoveUp)) direction.y -= 1.0;
                else if (input.heldActions.count(Action::MoveDown)) direction.y += 1.0;
                else if (input.heldActions.count(Action::MoveLeft)) direction.x -= 1.0;
                else if (input.heldActions.count(Action::MoveRight)) direction.x += 1.0;

                if (glm::length(direction) > 0) {
                    rigidBody.velocity = glm::normalize(direction) * glm::length(rigidBody.velocity);
                } else {
                    rigidBody.velocity = glm::vec2(0);
                }
            }

            transform.position.x += rigidBody.velocity.x * deltaTime;
            transform.position.y += rigidBody.velocity.y * deltaTime;
        }
    }
};

