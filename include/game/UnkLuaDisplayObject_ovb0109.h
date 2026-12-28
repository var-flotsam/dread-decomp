#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/WeakHandle.h"

// A display object as the scripts hold it: full userdata with the "__DisplayObjectType" metatable
// holding a counted weak handle on the object.
struct UnkLuaDisplayObject_ovb0109 {
    WeakHandle* handle;

    UnkWeakTarget* Get() const { return handle ? handle->target : nullptr; }
};
