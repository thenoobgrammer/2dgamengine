#pragma once

#include "../Components/CameraFollowComponent.h"
#include "../Components/TransformComponent.h"
#include "../Components/SpriteComponent.h"
#include "../ECS/EntityManager.h"
#include "../Game/Game.h"

#include <SDL.h>

class CameraMovementSystem: public System {
    public:
    CameraMovementSystem() {
        RequireComponent<CameraFollowComponent>();
        RequireComponent<TransformComponent>();
        RequireComponent<SpriteComponent>();
    }

    void Update(SDL_Rect& camera) {
        for (auto entity: GetSystemEntities()) {
            auto transform = entity.GetComponent<TransformComponent>();
            auto sprite = entity.GetComponent<SpriteComponent>();

            camera.x = transform.position.x - (camera.w / 2) + (sprite.width / 2);
            camera.y = transform.position.y - (camera.h / 2) + (sprite.height / 2);
        }
    }
};