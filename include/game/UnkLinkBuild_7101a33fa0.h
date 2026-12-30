#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/UnkLink_7101a33fa0.h"
#include "game/UnkTU341.h"

// Builds a link in place: its base's vtable, an empty path (step 10, flags 0xf, the default allocator), state 0,
// then its own vtable and an empty +0x38. The constructors of UnkFlatLink_7101a33fa0
// (game/UnkFlatLink_7101a33fa0.h), UnkGrownSet (game/UnkCallbackSetGrow.h) with this vtable,
// UnkSteamJetListHolder_l898fbc (game/UnkSteamJetComponent_l898fbc.h) and UnkWaterSet (game/UnkWaterPool.h), other
// views of the link, do the same. The comment of UnkFlatLink_7101a33fa0 names the rest of the views.
inline void BuildLink_7101a33fa0(UnkLink_7101a33fa0* link) {
    link->vtable = g_unk_7101a20998 + 2;
    link->path.data = nullptr;
    link->path.count = 0;
    link->path.capacity = 0;
    link->path.step = 10;
    link->path.grow_on_access = true;
    link->path.flags = 0xf;
    link->path.allocator = GetDefaultAllocator();
    link->state = 0;
    link->vtable = g_unk_7101a33fa0 + 2;
    link->field_0x38.handle.ptr = nullptr;
}
