#pragma once

#include "glm/vec2.hpp"

enum class CollisionType { Object, Damage, None };

struct BoxColliderComponent {
    int width;
    int height;
    glm::vec2 offset;
    CollisionType collisionType;

    BoxColliderComponent(int width = 0, int height = 0, glm::vec2 offset = glm::vec2(0.0, 0.0), CollisionType collisionType = CollisionType::None) {
        this->width = width;
        this->height = height;
        this->offset = offset;
        this->collisionType = collisionType;
    }
};