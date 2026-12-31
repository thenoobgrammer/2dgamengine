#pragma once

#include "glm/vec2.hpp"
#include "glm/vec3.hpp"

enum class CollisionType { Object, Damage, None };

struct BoxColliderComponent {
    glm::vec3 size;
    glm::vec3 offset;
    CollisionType collisionType;

    BoxColliderComponent(
        glm::vec3 size = glm::vec3(0),
        glm::vec3 offset = glm::vec3(0),
        CollisionType collisionType = CollisionType::None
        ) {
        this->size = size;
        this->offset = offset,
        this->collisionType = collisionType;
    }
};