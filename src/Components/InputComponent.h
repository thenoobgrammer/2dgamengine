#pragma once

#include <unordered_set>

enum class Action { MoveUp, MoveRight, MoveDown, MoveLeft, Motion, Cast, Interact, ViewInventory };

inline std::ostream& operator<<(std::ostream& os, Action a) {
    switch (a) {
        case Action::MoveUp:        return os << "MoveUp";
        case Action::MoveRight:     return os << "MoveRight";
        case Action::MoveDown:      return os << "MoveDown";
        case Action::MoveLeft:      return os << "MoveLeft";
        case Action::Cast:          return os << "Cast";
        case Action::Interact:      return os << "Interact";
        case Action::ViewInventory: return os << "ViewInventory";
    }
    return os << "Unknown";
}

struct InputComponent {
    std::unordered_set<Action> heldActions;
    InputComponent() {}
};

