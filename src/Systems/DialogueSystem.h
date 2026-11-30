#ifndef INC_2DGAMEENGINE_DIALOGUESYSTEM_H
#define INC_2DGAMEENGINE_DIALOGUESYSTEM_H
#include "../Components/InteractionComponent.h"
#include "../Components/SpriteComponent.h"
#include "../Components/TransformComponent.h"
#include "../ECS/EntityManager.h"
#include "../Events/InteractionEvent.h"

class DialogueSystem: public System {
public:
    DialogueSystem() {
        RequireComponent<TransformComponent>();
        RequireComponent<InteractionComponent>();
        RequireComponent<SpriteComponent>();
    }

    void Subscribe(std::unique_ptr<EventBus>& eventBus) {
        eventBus->Subscribe<InteractionEvent>(this, &DialogueSystem::onInteractionInitiated);
    }

    void onInteractionInitiated(InteractionEvent &event) {
        Logger::Log("Interacting with " + std::to_string(event.target.GetId()));
    }

    void Update() {
        for (auto &entity : GetSystemEntities()) {
            auto etransform = entity.GetComponent<TransformComponent>();
            auto esprite = entity.GetComponent<SpriteComponent>();
            auto edialogue = entity.GetComponent<InteractionComponent>();
        }
    }

    void render() {

    }
};

#endif
