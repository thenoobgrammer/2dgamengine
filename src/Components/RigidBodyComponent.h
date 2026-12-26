#ifndef INC_2DGAMEENGINE_RIGIDBODYCOMPONENT_H
#define INC_2DGAMEENGINE_RIGIDBODYCOMPONENT_H

#include "glm/glm.hpp"


struct RigidBodyComponent {
    glm::vec2 velocity;
    glm::vec2 direction;

    glm::vec2 upVeolcity;
    glm::vec2 rightVeolcity;
    glm::vec2 downVeolcity;
    glm::vec2 leftVeolcity;

    RigidBodyComponent(
        glm::vec2 velocity = glm::vec2(0.0,  0.0),
        glm::vec2 direction = glm::vec2(1.0,  0.0),

        glm::vec2 upVeolcity = glm::vec2(0.0f, 0.0f),
        glm::vec2 rightVeolcity = glm::vec2(0.0f, 0.0f),
        glm::vec2 downVeolcity = glm::vec2(0.0f, 0.0f),
        glm::vec2 leftVeolcity = glm::vec2(0.0f, 0.0f)
        ) {
        this->velocity = velocity;
        this->direction = direction;

        this->upVeolcity = velocity;
        this->rightVeolcity = velocity;
        this->downVeolcity = velocity;
        this->leftVeolcity = velocity;
    }
};


#endif //INC_2DGAMEENGINE_RIGIDBODYCOMPONENT_H