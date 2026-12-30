#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkActor.h"
#include "game/UnkManager_71726af468.h"
#include "types.h"

// Whether the manager's actor at +0x2a0 is `other`.
inline bool IsActor_0x2a0(const UnkManager_71726af468* manager, const UnkActor* other) {
    return *reinterpret_cast<UnkActor* const*>(manager->field_0x228 + (0x2a0 - 0x228)) == other;
}
