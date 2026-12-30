#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkLightManager.h"

// A counted reference to an entry's value.
struct UnkLightValueRef_7100e0a9dc {
    UnkLightValue_ovb0060* ptr;

    explicit UnkLightValueRef_7100e0a9dc(UnkLightValue_ovb0060* value) : ptr(nullptr) {
        if (value) {
            ++value->users;
            ptr = value;
        }
    }
    UnkLightValueRef_7100e0a9dc(const UnkLightValueRef_7100e0a9dc& other);
};
