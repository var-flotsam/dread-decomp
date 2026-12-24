#pragma once

// GUI::CPopUpComposition (tools/tu_map.py): the callback its pop-ups carry.
// Inferred names, layouts and comments are unchecked unless marked.
#include "types.h"

// A callback: an object and a function to call on it.
struct UnkPopUpHandler_b6032c {
    void* object;
    void (*function)(void*);

    UnkPopUpHandler_b6032c(const UnkPopUpHandler_b6032c& other) : object(other.object), function(other.function) {}
    UnkPopUpHandler_b6032c& operator=(const UnkPopUpHandler_b6032c& other) {
        object = other.object;
        function = other.function;
        return *this;
    }

    void Call() {
        if (function)
            function(object);
    }
};
