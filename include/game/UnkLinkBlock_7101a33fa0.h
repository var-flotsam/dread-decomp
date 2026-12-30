#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "types.h"

// A 0x48-byte block whose first 0x40 bytes are a link (vtable g_unk_7101a33fa0, built over g_unk_7101a20998), with
// every member plain, so that the whole block can be cleared at once. UnkFlatLink_7101a33fa0
// (game/UnkFlatLink_7101a33fa0.h) is another view of those 0x40 bytes, and its comment names more.
// UnkCallbackSetElem_7101a33fa0 (game/UnkCallbackSet_7101a33fa0.h), UnkElement_7101a33fa0
// (game/UnkElement_7101a33fa0.h), UnkThermalLink_b0279 (game/UnkThermalLink_b0279.h), UnkWaterLevelEntry
// (game/UnkWaterPool.h) and UnkMovedCallbackEntry (game/UnkMovedCallbackEntry.h) are 0x48-byte types that start with
// the link too.
struct UnkLinkBlock_7101a33fa0 {
    void** vtable;
    u64 field_0x8;
    u64 field_0x10;
    u32 field_0x18;
    bool field_0x1c;
    u32 field_0x20;
    base::IAllocator* field_0x28;
    u32 field_0x30;
    u64 field_0x38;
    u64 field_0x40;
};
