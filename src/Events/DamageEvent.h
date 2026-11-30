#ifndef INC_2DGAMEENGINE_DAMAGEEVENT_H
#define INC_2DGAMEENGINE_DAMAGEEVENT_H

#include "../ECS/EntityManager.h"
#include "../EventBus/Event.h"

class DamageEvent: public Event {
  public:
    Entity target;
    int damage;
    DamageEvent(Entity target, int damage): target(target), damage(damage) {}
};

#endif
