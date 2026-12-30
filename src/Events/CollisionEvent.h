#pragma once

#include "../ECS/EntityManager.h"
#include "../EventBus/Event.h"


class CollisionEvent: public Event {
    public:
        Entity a;
        Entity b;

        CollisionEvent(Entity a, Entity b): a(a), b(b) {
            Logger::Log("Entity a " + a.GetComponent<NameComponent>().name + "collided with Entity b " + b.GetComponent<NameComponent>().name);
        }
};