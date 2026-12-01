#ifndef INC_2DGAMEENGINE_INVENTORYCOMPONENT_H
#define INC_2DGAMEENGINE_INVENTORYCOMPONENT_H
#include "../ECS/EntityManager.h"

struct InventoryComponent {
    std::vector<Entity> items;
    int maxSlot;
    bool expanded;

    InventoryComponent(std::vector<Entity> items = {}, int maxSlot = 20, bool expanded = false) {
        this->items = items;
        this->maxSlot = maxSlot;
        this->expanded = expanded;
    }
};

#endif
