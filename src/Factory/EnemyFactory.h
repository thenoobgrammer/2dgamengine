#ifndef INC_2DGAMEENGINE_ENEMY_H
#define INC_2DGAMEENGINE_ENEMY_H
#include "../Components/AIComponent.h"
#include "../Components/elements/AIBehavior.h"
#include "../Components/elements/DropItem.h"
#include "../ECS/EntityManager.h"
#include "glm/vec2.hpp"

enum class EnemyType {
    Tank,
    Truck,
    Skeleton,
    None
};

struct EnemyVariantProperty {
    int health;
    int damage;
    float chaseSpeed;
    std::string spriteId;
    int spriteWidth;
    int spriteHeight;
    std::vector<DropItem> lootTable;
    AIBehavior behavior;
};

struct EnemyData {
    std::string name;
    std::unordered_map<std::string, EnemyVariantProperty> variants;
};

class EnemyFactory {
    Registry *registry = nullptr;
    std::unordered_map<EnemyType, EnemyData> enemyDatabase;


  public:
    EnemyFactory(const std::unique_ptr<Registry> &registry);
    void Spawn(EnemyType type, std::string variant, glm::vec2 position, int count);
    void LoadEnemies();
    static EnemyType EnemyTypeFromString(const std::string& str);

};

#endif
