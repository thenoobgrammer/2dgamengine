#pragma once

#include "glm/vec2.hpp"
#include "glm/vec3.hpp"

enum class CollisionType { Object, Damage, None };

struct BoxColliderComponent {
    int width;
    int height;
    int depth;
    glm::vec2 offset;
    glm::vec3 offset3d;
    CollisionType collisionType;
    glm::vec3 size;

    BoxColliderComponent(
        int width = 0,
        int height = 0,
        int depth = 0,
        glm::vec2 offset = glm::vec2(0),
        CollisionType collisionType = CollisionType::None,
        glm::vec3 offset3d = glm::vec3(0),
        glm::vec3 size = glm::vec3(0)
        ) {
        this->width = width;
        this->height = height;
        this->depth = depth;
        this->offset = offset;
        this->collisionType = collisionType;
        this->offset3d = offset3d;
        this->size = size;
    }
};