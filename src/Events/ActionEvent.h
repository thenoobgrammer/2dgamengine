#pragma once

#include "../EventBus/Event.h"
#include "../Components/InputComponent.h"

class ActionEvent: public Event {
public:
    Action action;
    bool pressed;
    ActionEvent(Action action, bool pressed = false) : action(action), pressed(pressed) {
        Logger::Log(ActionToString(action) + " was pressed");
    }
};
