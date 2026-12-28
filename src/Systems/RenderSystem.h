#ifndef INC_2DGAMEENGINE_RENDERSYSTEM_H
#define INC_2DGAMEENGINE_RENDERSYSTEM_H

#include <algorithm>
#include <SDL_render.h>

#include "../AssetStore/AssetStore.h"
#include "../Components/SpriteComponent.h"
#include "../Components/TransformComponent.h"
#include "../ECS/EntityManager.h"
#include "QuadRenderer.h"


class RenderSystem: public System{
    public:
        RenderSystem() {
            RequireComponent<TransformComponent>();
            RequireComponent<SpriteComponent>();
        }

        void Update(const QuadRenderer& quadRenderer, const std::unique_ptr<AssetStore>& assetStore, SDL_Rect camera) {
        // void Update(SDL_Renderer* renderer, const std::unique_ptr<AssetStore>& assetStore, SDL_Rect camera) {
            struct RenderableEntity {
                TransformComponent transform;
                SpriteComponent sprite;
            };
            std::vector<RenderableEntity> renderableEntities;
            for (auto entity: GetSystemEntities()) {
                RenderableEntity renderableEntity;
                renderableEntity.transform = entity.GetComponent<TransformComponent>();
                renderableEntity.sprite = entity.GetComponent<SpriteComponent>();
                renderableEntities.emplace_back(renderableEntity);
            }

            std::sort(renderableEntities.begin(), renderableEntities.end(), [](const RenderableEntity& a, const RenderableEntity& b) {
                return a.sprite.zIndex < b.sprite.zIndex;
            });
            Logger::Log("entities: " + std::to_string(renderableEntities.size()));
            for (auto entity: renderableEntities) {
                const auto transform = entity.transform;
                const auto sprite = entity.sprite;

                const int offsetX = (Game::windowWidth - camera.w) / 2;
                const int offsetY = (Game::windowHeight - camera.h) / 2;
                
                quadRenderer.Draw(
                    assetStore->GetTextureGL(sprite.assetId),
                    sprite.srcRect,
                    transform.position.x - (sprite.isFixed ? 0 : camera.x) + offsetX,
                    transform.position.y - (sprite.isFixed ? 0 : camera.y) + offsetY,
                    sprite.width * transform.scale.x,
                    sprite.height * transform.scale.y,
                    transform.rotation);

                // SDL_Rect srcRect = sprite.srcRect;
                // SDL_Rect dstRect = {
                //     static_cast<int>(transform.position.x - (sprite.isFixed ? 0 : camera.x) + offsetX),
                //     static_cast<int>(transform.position.y - (sprite.isFixed ? 0 : camera.y) + offsetY),
                //     static_cast<int>(sprite.width * transform.scale.x),
                //     static_cast<int>(sprite.height * transform.scale.y)
                // };
                //
                // if (sprite.assetId.empty()) {
                //     SDL_SetRenderDrawColor(renderer, 0, 190, 0, 0);
                //     SDL_RenderDrawRect(renderer, &dstRect);
                // } else {
                //     SDL_RenderCopyEx(
                //         renderer,
                //         assetStore->GetTexture(sprite.assetId),
                //         &srcRect,
                //         &dstRect,
                //         transform.rotation,
                //         NULL,
                //         SDL_FLIP_NONE
                //     );
                // }
            }
        }
};


#endif //INC_2DGAMEENGINE_RENDERSYSTEM_H