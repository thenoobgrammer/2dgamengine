#include "ItemFactory.h"

#include "../Components/BoxColliderComponent.h"
#include "../Components/ConsumableComponent.h"
#include "../Components/DropAnimationComponent.h"
#include "../Components/ItemComponent.h"
#include "../Components/NameComponent.h"
#include "../Components/SpriteComponent.h"
#include "../Components/TransformComponent.h"

ItemFactory::ItemFactory(const std::unique_ptr<Registry> &registry) : registry(registry.get()) {}

void ItemFactory::Spawn(const Item& item, glm::vec3 position, int count) const {
    for (int i = 0; i < count; i++) {
        Entity newEntity = this->registry->CreateEntity();
        newEntity.AddComponent<NameComponent>();
        newEntity.AddComponent<SpriteComponent>("", 16, 16, 1);
        newEntity.AddComponent<BoxColliderComponent>(glm::vec3(0.5, 0.5, 0.5));
        newEntity.AddComponent<TransformComponent>(position);
        newEntity.AddComponent<ItemComponent>(item.name, item.description);
        float angle = (rand() % 360) * M_PI / 180.0f;
        float speed = 50.0f + rand() % 100;
        auto velocity = glm::vec3(cos(angle) * speed, 0, -speed);
        newEntity.AddComponent<DropAnimationComponent>(velocity);
        if (item.consumable) {
            newEntity.AddComponent<ConsumableComponent>();
        }
    }
}
