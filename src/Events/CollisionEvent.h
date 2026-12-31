#pragma once

#include "../Components/NameComponent.h"
#include "../ECS/EntityManager.h"
#include "../EventBus/Event.h"


class CollisionEvent: public Event {
    public:
        Entity a;
        Entity b;
        glm::bvec3 overlappedBefore;

        CollisionEvent(Entity a, Entity b, glm::bvec3 overlappedBefore = glm::vec3(0)): a(a), b(b), overlappedBefore(overlappedBefore) {
            // Logger::Log("Entity a " + a.GetComponent<NameComponent>().name + "collided with Entity b " + b.GetComponent<NameComponent>().name);
        }
};