#pragma once

#include "glm/vec2.hpp"
#include "glm/vec3.hpp"

enum class CollisionType { Object, Damage, None };

struct BoxColliderComponent {
    glm::vec3 size;
    CollisionType collisionType;

    BoxColliderComponent(
        glm::vec3 size = glm::vec3(0),
        CollisionType collisionType = CollisionType::None
        ) {
        this->size = size;
        this->collisionType = collisionType;
    }
};