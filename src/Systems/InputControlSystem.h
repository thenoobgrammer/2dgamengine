#pragma once
#include <memory>
#include <optional>

#include "MovementSystem.h"
#include "../EventBus/EventBus.h"
#include "../Events/InputEvent.h"
#include "../Events/MouseEvent.h"


class InputControlSystem : public System {
    private:
        EventBus* eventBus = nullptr;
    public:
        InputControlSystem() {
            RequireComponent<SettingsComponent>();
        }

        void Subscribe(std::unique_ptr<EventBus>& eventBus) {
            this->eventBus = eventBus.get();
            eventBus->Subscribe<InputEvent>(this, &InputControlSystem::onInput);
        }

        void onInput(InputEvent &e) {
            if (e.event.type == SDL_MOUSEMOTION) {
                eventBus->Emit<MouseEvent>(e.event.motion);
                return;
            }
            const auto binding = toBinding(e);
            if (!binding)
                return;

            // if (e.event.type == SDL_KEYDOWN && e.event.key.repeat != 0)
            //     return;

            const bool pressed = isPress(e);

            for (auto entity : GetSystemEntities()) {
                auto& input = entity.GetComponent<InputComponent>();
                const auto action = toAction(*binding, entity.GetComponent<SettingsComponent>());
                if (!action)
                    continue;
                if (pressed)
                    input.heldActions.insert(*action);
                else
                    input.heldActions.erase(*action);
                Logger::Log("pressed " + std::to_string(pressed));
                eventBus->Emit<ActionEvent>(*action, pressed);
            }
        }

        void Update() {}

        static std::optional<Binding> toBinding(InputEvent &ie) {
            switch (ie.event.type) {
                case SDL_KEYDOWN:
                case SDL_KEYUP:
                    return KeyInput{ie.event.key.keysym.sym};
                case SDL_MOUSEBUTTONDOWN:
                case SDL_MOUSEBUTTONUP:
                    return MouseInput{ie.event.button.button};
                case SDL_CONTROLLERBUTTONDOWN:
                case SDL_CONTROLLERBUTTONUP:
                    return JoystickPadButtonInput{ static_cast<SDL_GameControllerButton>(ie.event.cbutton.button) };
                default:
                    return std::nullopt;
            }
        }

        static std::optional<Action> toAction(const Binding& b, const SettingsComponent& s) {
            if (b == s.moveUp)        return Action::MoveUp;
            if (b == s.moveRight)     return Action::MoveRight;
            if (b == s.moveDown)      return Action::MoveDown;
            if (b == s.moveLeft)      return Action::MoveLeft;
            if (b == s.cast)          return Action::Cast;
            if (b == s.interact)      return Action::Interact;
            if (b == s.viewInventory) return Action::ViewInventory;
            if (b == s.collisionBox) return Action::CollisionBox;
            return std::nullopt;
        }

        static bool isPress(InputEvent &ie) {
            return ie.event.type == SDL_KEYDOWN
                || ie.event.type == SDL_MOUSEBUTTONDOWN
                || ie.event.type == SDL_CONTROLLERBUTTONDOWN
                || ie.event.type == SDL_CONTROLLERAXISMOTION;
        };
};
