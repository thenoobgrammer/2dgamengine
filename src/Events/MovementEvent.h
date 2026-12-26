#pragma once

#include <SDL.h>

enum class Direction { Up, Right, Down, Left };

class MovementEvent: public Event {
public:
    SDL_KeyCode keycode;
    Direction dir;
    MovementEvent(Direction dir, SDL_KeyCode keycode) : keycode(keycode), dir(dir) {}
};
