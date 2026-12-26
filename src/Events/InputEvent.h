#pragma once
#include <SDL_events.h>

class InputEvent: public Event {
public:
    SDL_Event event;
    InputEvent(SDL_Event event) : event(event) {}
};
