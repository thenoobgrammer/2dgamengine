# pragma once

#include "../Components/InputComponent.h"
#include "../Components/RigidBodyComponent.h"
#include "../Components/TransformComponent.h"
#include "../Components/SettingsComponent.h"
#include "../Components/PlayerComponent.h"
#include "../ECS/EntityManager.h"
#include "SDL_keycode.h"
#include "../Components/NameComponent.h"
#include "../Components/TagComponent.h"
#include "../Events/ActionEvent.h"
#include "../Events/CollisionEvent.h"

class MovementSystem: public System {
public:
    MovementSystem() {
        RequireComponent<TransformComponent>();
        RequireComponent<RigidBodyComponent>();
    }

    void Subscribe(std::unique_ptr<EventBus>& eventBus) {
        eventBus->Subscribe<ActionEvent>(this, &MovementSystem::onMove);
        eventBus->Subscribe<CollisionEvent>(this, &MovementSystem::onStop);
    }

    static bool Matches(const Binding& b, SDL_KeyCode key) {
        auto* k = std::get_if<KeyInput>(&b);
        return k && k->key == key;
    }

    // TODO: enleve ce code de merde
    void onMove(ActionEvent &ae) {
        if (!ae.pressed) return;

        for (auto entity: GetSystemEntities()) {
            auto& input = entity.GetComponent<InputComponent>();
            auto& sprite = entity.GetComponent<SpriteComponent>();
            auto& rigidBody = entity.GetComponent<RigidBodyComponent>();

            // applies movement vectors
            auto move = [&](Action action, glm::vec3 direction, int row) {
                input.heldActions.insert(action);
                rigidBody.direction = direction;
                sprite.srcRect.y = sprite.height * row;
            };

            switch (ae.action) {
                case Action::MoveUp: move(ae.action, {0, 0, -1}, 0); break;
                case Action::MoveRight: move(ae.action, {1, 0, 0}, 1); break;
                case Action::MoveDown: move(ae.action, {0, 0, 1}, 2); break;
                case Action::MoveLeft: move(ae.action, {-1, 0, 0}, 3); break;
                default: break;
            }
        }
    }

    void onStop(CollisionEvent& ce) {
        auto& aTag = ce.a.GetComponent<TagComponent>();
        auto& bTag = ce.b.GetComponent<TagComponent>();
        if (aTag.tag == Tag::Obstacle && bTag.tag == Tag::Player) {
            auto& transform = ce.b.GetComponent<TransformComponent>();
            transform.position = transform.previousPosition;
        } else if (bTag.tag == Tag::Obstacle && aTag.tag == Tag::Player) {
            auto& transform = ce.a.GetComponent<TransformComponent>();
            transform.position = transform.previousPosition;
        }
    }

    void Update(double deltaTime) {
        for (auto entity: GetSystemEntities()) {
            auto& transform = entity.GetComponent<TransformComponent>();
            auto& input = entity.GetComponent<InputComponent>();
            auto& rigidBody = entity.GetComponent<RigidBodyComponent>();

            glm::vec3 direction(0);
            if (entity.HasComponent<PlayerComponent>()) {
                Logger::Log("we are in the movement system");
                if (input.heldActions.count(Action::MoveUp)) direction.z -= 1.0;
                else if (input.heldActions.count(Action::MoveDown)) direction.z += 1.0;
                else if (input.heldActions.count(Action::MoveLeft)) direction.x -= 1.0;
                else if (input.heldActions.count(Action::MoveRight)) direction.x += 1.0;

                if (glm::length(direction) > 0) {
                    rigidBody.velocity = glm::normalize(direction) * glm::length(rigidBody.baseVelocity);
                } else {
                    rigidBody.velocity = glm::vec3(0);
                }
            }
            transform.previousPosition = transform.position;
            transform.position.x += rigidBody.velocity.x * deltaTime;
            transform.position.z += rigidBody.velocity.z * deltaTime;
        }
    }
};

