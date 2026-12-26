#pragma once
#include "../ECS/EntityManager.h"
#include "../Components/ProjectileEmitterComponent.h"

class MouseControlSystem : public System {
    private:
        EventBus* eventBus = nullptr;
    public:
        MouseControlSystem() {
            RequireComponent<ProjectileEmitterComponent>();
        }

        void Subscribe(std::unique_ptr<EventBus>& eventBus) {
            this->eventBus = eventBus.get();
            eventBus->Subscribe<ActionEvent>(this, &MouseControlSystem::onMouseButtonPress);
        }

        void onMouseButtonPress(ActionEvent& ae) {
            if (!ae.pressed) return;

            if (ae.action == Action::Cast) {
                for (auto entity: GetSystemEntities()) {
                    auto& projectile = entity.GetComponent<ProjectileEmitterComponent>();
                    projectile.shouldEmit = true;
                    projectile.velocity = glm::vec2(1.0) * 400.0f;
                }
            }
        }
};