#pragma once
#include <SDL_events.h>
#include <variant>

struct KeyInput {
    SDL_Keycode key;
    bool operator==(const KeyInput& o) const { return key == o.key; };
};
struct MouseInput {
    Uint8 button;
    bool operator==(const MouseInput& o) const { return button == o.button; };
};
struct JoystickPadButtonInput {
    SDL_GameControllerButton button;
    bool operator==(const JoystickPadButtonInput& o) const { return button == o.button; };
};
struct JoystickPadAxisInput {
    SDL_GameControllerAxis axis;
    bool operator==(const JoystickPadAxisInput& o) const { return axis == o.axis; };
};

using Binding = std::variant<KeyInput, MouseInput, JoystickPadButtonInput, JoystickPadAxisInput>;

struct SettingsComponent {
    public:
        // Controls
        Binding moveUp = KeyInput{SDLK_w};
        Binding moveRight = KeyInput{SDLK_d};
        Binding moveLeft = KeyInput{SDLK_a};
        Binding moveDown = KeyInput{SDLK_s};
        Binding jump = KeyInput{SDLK_SPACE};
        Binding cast = MouseInput{SDL_BUTTON_LEFT};
        Binding interact = KeyInput{SDLK_e};
        Binding viewInventory = KeyInput{SDLK_TAB};
        Binding collisionBox = KeyInput{SDLK_BACKQUOTE};

        SettingsComponent() {};
};

// std::ostream& operator<<(std::ostream& os, const SettingsComponent& s) {
//     return os << s.moveLeft << " || "
// }