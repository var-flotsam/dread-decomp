#pragma once

// What GUI::CHUD keeps beyond the engine's types (the names are inferred).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <memory>

#include "base/DeferredSet.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

// What the callbacks in the game manager's set at +0x1ba8 get when what the player holds of an item changes.
struct ItemChange {
    base::global::CStrId item;
    s32 field_0x8;
    bool added;  // CHUD_UpdateMissileCounterOnItemChange plays "OnMissileFill" when it is set
};
static_assert(sizeof(ItemChange) == 0x10, "ItemChange layout");

using ItemChangeCallback = base::DeferredCallback<const ItemChange&>;
static_assert(sizeof(ItemChangeCallback) == 0x18, "ItemChangeCallback layout");
