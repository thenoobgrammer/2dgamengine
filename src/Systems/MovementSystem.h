# pragma once

#include "../Components/InputComponent.h"
#include "../Components/RigidBodyComponent.h"
#include "../Components/TransformComponent.h"
#include "../Components/SettingsComponent.h"
#include "../Components/PlayerComponent.h"
#include "../ECS/EntityManager.h"
#include "../Components/TagComponent.h"
#include "../Events/ActionEvent.h"
#include "../Events/CollisionEvent.h"

class MovementSystem: public System {
public:
    MovementSystem() {
        RequireComponent<TransformComponent>();
        RequireComponent<RigidBodyComponent>();
        RequireComponent<BoxColliderComponent>();
    }

    void Subscribe(std::unique_ptr<EventBus>& eventBus) {
        eventBus->Subscribe<ActionEvent>(this, &MovementSystem::onMove);
        eventBus->Subscribe<CollisionEvent>(this, &MovementSystem::onCollide);
    }

    void onMove(ActionEvent &ae) {
        if (!ae.pressed) return;

        for (auto entity: GetSystemEntities()) {
            auto& input = entity.GetComponent<InputComponent>();
            auto& rigidBody = entity.GetComponent<RigidBodyComponent>();

            input.heldActions.insert(ae.action);

            if (ae.action == Action::MoveUp) rigidBody.direction = {0, 0, -1};
            if (ae.action == Action::MoveRight) rigidBody.direction = {1, 0, 0};
            if (ae.action == Action::MoveDown) rigidBody.direction = {0, 0, 1};
            if (ae.action == Action::MoveLeft) rigidBody.direction = {-1, 0, 0};
            if (ae.action == Action::Jump) rigidBody.direction = {0, 1, 0};
        }
    }

    void onCollide(CollisionEvent& ce) {
        auto aTag = ce.a.GetComponent<TagComponent>().tag;
        auto bTag = ce.b.GetComponent<TagComponent>().tag;

        if (aTag == Tag::Obstacle && bTag != Tag::Obstacle) pushBack(ce.b, ce.overlappedBefore);
        if (bTag == Tag::Obstacle && aTag != Tag::Obstacle) pushBack(ce.a, ce.overlappedBefore);
    }

    void pushBack(Entity mover, glm::bvec3 overlappedBefore) {
        auto& transform = mover.GetComponent<TransformComponent>();

        if (!overlappedBefore.x) transform.position.x = transform.previousPosition.x;
        if (!overlappedBefore.y) transform.position.y = transform.previousPosition.y;
        if (!overlappedBefore.z) transform.position.z = transform.previousPosition.z;
    }

    void Update(double deltaTime) {
        for (auto entity: GetSystemEntities()) {
            auto& rigidBody = entity.GetComponent<RigidBodyComponent>();
            auto& transform = entity.GetComponent<TransformComponent>();

            transform.previousPosition = transform.position;

            if (rigidBody.mass.y > 0) {
                rigidBody.velocity.y -= GRAVITY * deltaTime;
            }
        }
        for (auto entity: GetSystemEntities()) {
            auto& transform = entity.GetComponent<TransformComponent>();
            auto& input = entity.GetComponent<InputComponent>();
            auto& rigidBody = entity.GetComponent<RigidBodyComponent>();

            glm::vec3 direction(0);

            if (entity.HasComponent<PlayerComponent>()) {
                if (input.heldActions.count(Action::MoveUp)) direction.z -= 1.0;
                if (input.heldActions.count(Action::MoveDown)) direction.z += 1.0;
                if (input.heldActions.count(Action::MoveLeft)) direction.x -= 1.0;
                if (input.heldActions.count(Action::MoveRight)) direction.x += 1.0;
                if (input.heldActions.count(Action::Jump)) direction.y += 1.0;

                if (glm::length(direction) > 0 && !input.heldActions.count(Action::Jump)) {
                    rigidBody.velocity.x = glm::normalize(direction).x * glm::length(rigidBody.baseVelocity);
                    rigidBody.velocity.z = glm::normalize(direction).z * glm::length(rigidBody.baseVelocity);
                } else if (glm::length(direction) > 0 && input.heldActions.count(Action::Jump)) {
                    rigidBody.velocity = glm::normalize(direction) * glm::length(rigidBody.baseVelocity);
                } else {
                    rigidBody.velocity = glm::vec3(0, rigidBody.velocity.y ,0);
                }
            }

            transform.position.x += rigidBody.velocity.x * deltaTime;
            transform.position.y += rigidBody.velocity.y * deltaTime;
            transform.position.z += rigidBody.velocity.z * deltaTime;
        }
    }
};

