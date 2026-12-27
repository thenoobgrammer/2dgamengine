#pragma once

#include "glm/glm.hpp"


struct RigidBodyComponent {
    glm::vec2 velocity;
    glm::vec2 direction;
    glm::vec2 baseVelocity;

    RigidBodyComponent(
        glm::vec2 velocity = glm::vec2(0.0f,  0.0f),
        glm::vec2 direction = glm::vec2(1.0,  0.0),
        glm::vec2 baseVelocity = glm::vec2(0.0f,  0.0f)
        ) {
        this->velocity = velocity;
        this->direction = direction;
        this->baseVelocity = baseVelocity;
    }
};
