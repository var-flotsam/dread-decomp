#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/ErasedValueVector.h"
#include "base/global/CRntVector.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/UnkTU341.h"
#include "types.h"

// A link (vtable g_unk_7101a33fa0, built over g_unk_7101a20998) with its vtable and its array as plain fields.
// CGameLink<CEntity> (game/CGameLink.h), UnkLink_7101a33fa0 (game/UnkLink_7101a33fa0.h), UnkCallbackSet_7101a33fa0
// (game/UnkCallbackSet_7101a33fa0.h), UnkMovedCallbackSet (game/UnkMovedCallbackEntry.h), UnkCallbackSet
// (base/UnkCallbackSet.h), UnkGrownSet (game/UnkCallbackSetGrow.h) with this vtable, UnkAccessLink_la6e354
// (game/UnkLink_71007b0e04.h), UnkEntityLink_l8d1604 (game/UnkDoorLife_l8d1604.h), UnkResolvedLink
// (game/UnkResolvedLink.h), UnkWaterSet (game/UnkWaterPool.h), UnkSteamJetListHolder_l898fbc
// (game/UnkSteamJetComponent_l898fbc.h) and the starts of UnkElement_7101a33fa0 (game/UnkElement_7101a33fa0.h) and
// UnkThermalLink_b0279 (game/UnkThermalLink_b0279.h) are other views.
struct UnkFlatLink_7101a33fa0 {
    void* vtable;
    ErasedValue* data;  // 0x8, an ErasedValueVector written as flat members
    u32 count;
    u32 capacity;
    u32 step;
    bool grow_on_access;
    u32 flags;
    base::IAllocator* allocator;
    u32 field_0x30;
    base::CountedRef field_0x38;

    ErasedValueVector* Vector() { return reinterpret_cast<ErasedValueVector*>(&data); }
    const ErasedValueVector* Vector() const { return reinterpret_cast<const ErasedValueVector*>(&data); }

    UnkFlatLink_7101a33fa0() {
        vtable = reinterpret_cast<char*>(g_unk_7101a20998) + 0x10;
        data = nullptr;
        count = 0;
        capacity = 0;
        step = 10;
        grow_on_access = true;
        flags = 0xf;
        allocator = GetDefaultAllocator();
        field_0x30 = 0;
        vtable = reinterpret_cast<char*>(g_unk_7101a33fa0) + 0x10;
        field_0x38.ptr = nullptr;
    }
};
static_assert(sizeof(UnkFlatLink_7101a33fa0) == 0x40, "layout");
