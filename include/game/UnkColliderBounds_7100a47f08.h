#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkBvhBox.h"
#include "game/UnkCollider.h"
#include "game/UnkColliderBounds.h"
#include "types.h"

// Slot 0x58 with the result fn_7100a47f08 and fn_7100a4bd54 read; UnkCollider declares it without one.
static inline u32 CallSlot0x58(UnkCollider* collider) {
    return reinterpret_cast<u32 (*)(UnkCollider*)>((*reinterpret_cast<void***>(collider))[0x58 / 8])(collider);
}

// A copy of the collider's bounds.
static inline UnkBvhBox BoundsOf(const UnkCollider& collider) {
    return {collider.minX, collider.minY, collider.maxX, collider.maxY};
}
