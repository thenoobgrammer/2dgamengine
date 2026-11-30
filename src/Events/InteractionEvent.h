#ifndef INC_2DGAMEENGINE_INTERACTIONEVENT_H
#define INC_2DGAMEENGINE_INTERACTIONEVENT_H

#include "../ECS/EntityManager.h"
#include "../EventBus/Event.h"

class InteractionEvent: public Event {
public:
    Entity target;
    InteractionEvent(Entity target) : target(target) {};
};

#endif
