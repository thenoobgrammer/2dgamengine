#pragma once

#include <glm/glm.hpp>

struct TransformComponent {
    glm::vec3 position;
    glm::vec3 previousPosition;
    glm::vec3 scale;
    double rotation;

    TransformComponent(glm::vec3 position = glm::vec3(0),
                       glm::vec3 scale = glm::vec3(1.0f),
                       double rotation = 0.0) {
        this->position = position;
        this->previousPosition = position;
        this->scale = scale;
        this->rotation = rotation;
    }
};
