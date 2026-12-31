#pragma once

#include "glm/glm.hpp"


struct RigidBodyComponent {
    glm::vec3 velocity;
    glm::vec3 direction;
    glm::vec3 baseVelocity;
    glm::vec3 mass;

    RigidBodyComponent(
        glm::vec3 velocity = glm::vec3(0),
        glm::vec3 direction = glm::vec3(1.0f,  0.0f, 1.0f),
        glm::vec3 baseVelocity = glm::vec3(0),
        glm::vec3 mass = glm::vec3(0)
        ) {
        this->velocity = velocity;
        this->direction = direction;
        this->baseVelocity = baseVelocity;
        this->mass = mass;
    }
};
