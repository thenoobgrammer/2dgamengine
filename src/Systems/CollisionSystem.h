#pragma once

#include "MovementSystem.h"
#include "../Components/BoxColliderComponent.h"
#include "../Components/NameComponent.h"
#include "../Components/SpriteComponent.h"
#include "../Components/TransformComponent.h"
#include "../ECS/EntityManager.h"
#include "../EventBus/EventBus.h"
#include "../Events/CollisionEvent.h"
#include "../Events/InputEvent.h"

struct BoxCollision {
    glm::vec3 position;
    double w;
    double h;
    double d;
};

class CollisionSystem: public System {
    public:
        CollisionSystem() {
            RequireComponent<TransformComponent>();
            RequireComponent<BoxColliderComponent>();
            RequireComponent<SpriteComponent>();
        }

        void Update(std::unique_ptr<EventBus>& eventBus) {
            auto entities = GetSystemEntities();

            for (auto i = entities.begin(); i != entities.end(); i++) {
                Entity a = *i;
                auto aTransform = a.GetComponent<TransformComponent>();
                auto aCollider = a.GetComponent<BoxColliderComponent>();

                for (auto j = i; j != entities.end(); j++) {
                    Entity b = *j;

                    if (a == b)
                        continue;

                    auto bTransform = b.GetComponent<TransformComponent>();
                    auto bCollider = b.GetComponent<BoxColliderComponent>();

                    BoxCollision boxA = {aTransform.position, aCollider.size.x, aCollider.size.y, aCollider.size.z};
                    BoxCollision boxB = {bTransform.position, bCollider.size.x, bCollider.size.y, bCollider.size.z};

                    if (CheckBoxAABBCollision(boxA, boxB)) {
                        eventBus->Emit<CollisionEvent>(a, b);
                    }
                }
            }
        }

        void RenderCollisionBox(MeshRenderer* renderer, GLuint meshProgram, const MeshData& cube) const {
            glUseProgram(meshProgram);
            GLint modelLocation = glGetUniformLocation(meshProgram, "model");
            GLint colorLocation = glGetUniformLocation(meshProgram, "objectColor");

            renderer->vertices = cube.vertices;
            renderer->indices = cube.indices;

            glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

            for (auto entity: GetSystemEntities()) {
                auto& collider = entity.GetComponent<BoxColliderComponent>();
                auto& transform = entity.GetComponent<TransformComponent>();

                glm::mat4 model = glm::translate(glm::mat4(1.0f), transform.position);
                model = glm::scale(model, collider.size);

                glUniformMatrix4fv(modelLocation, 1, GL_FALSE, glm::value_ptr(model));
                glUniform3f(colorLocation, 1.0f, 0.0f, 0.0f);
                renderer->Draw();
            }

            glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        }

        static bool CheckBoxAABBCollision(BoxCollision boxA, BoxCollision boxB) {
            return std::abs(boxB.position.x - boxA.position.x) < (boxA.w + boxB.w) / 2 &&
                   std::abs(boxB.position.y - boxA.position.y) < (boxA.h + boxB.h) / 2 &&
                   std::abs(boxB.position.z - boxA.position.z) < (boxA.d + boxB.d) / 2;
        }
};
