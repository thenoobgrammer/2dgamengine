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
            eventBus->Subscribe<MouseEvent>(this, &MouseControlSystem::onMouseButtonPress);
        }

        void onMouseButtonPress(MouseEvent& e) {
            if (e.buttonEvent.button == SDL_BUTTON_LEFT) {
                for (auto entity: GetSystemEntities()) {
                    auto& projectile = entity.GetComponent<ProjectileEmitterComponent>();
                    projectile.shouldEmit = true;
                    projectile.velocity = glm::vec2(1.0) * 400.0f;
                }
            }
        }
};