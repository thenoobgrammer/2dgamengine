#pragma once

#include <unordered_set>
#include <fstream>

enum class Action { MoveUp, MoveRight, MoveDown, MoveLeft, Jump, Motion, Cast, Interact, ViewInventory, CollisionBox };

inline std::ostream& operator<<(std::ostream& os, Action a) {
    switch (a) {
        case Action::MoveUp:        return os << "MoveUp";
        case Action::MoveRight:     return os << "MoveRight";
        case Action::MoveDown:      return os << "MoveDown";
        case Action::MoveLeft:      return os << "MoveLeft";
        case Action::Jump:      return os << "Jump";
        case Action::Cast:          return os << "Cast";
        case Action::Interact:      return os << "Interact";
        case Action::ViewInventory: return os << "ViewInventory";
        case Action::CollisionBox:  return os << "CollisionBox";
    }
    return os << "Unknown";
}

// Temp
std::string ActionToString(Action action) {
    switch (action) {
        case Action::MoveUp:        return "MoveUp";
        case Action::MoveRight:     return "MoveRight";
        case Action::MoveDown:      return "MoveDown";
        case Action::MoveLeft:      return "MoveLeft";
        case Action::Jump:          return "Jump";
        case Action::Motion:        return "Motion";
        case Action::Cast:          return "Cast";
        case Action::Interact:      return "Interact";
        case Action::ViewInventory: return "ViewInventory";
        case Action::CollisionBox:  return "CollisionBox";
    }
    return "Unknown";
}

struct InputComponent {
    std::unordered_set<Action> heldActions;
    InputComponent() {}
};

