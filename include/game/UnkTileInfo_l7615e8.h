#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkTileEntry_bt.h"
#include "types.h"

// An element (0x48 bytes) of the array fn_71007615e8 appends to and fn_71007610d4 inserts into, moved in.
struct UnkTileInfo_l7615e8 {
    u32 field_0x0;
    u32 field_0x4;
    u32 field_0x8;
    base::global::CStrId field_0x10;
    base::global::CRntVector<UnkTileEntry_bt> field_0x18;
    u8 field_0x40;

    UnkTileInfo_l7615e8(UnkTileInfo_l7615e8&& other)
        : field_0x0(other.field_0x0), field_0x4(other.field_0x4), field_0x8(other.field_0x8),
          field_0x10(other.field_0x10),
          field_0x18(static_cast<base::global::CRntVector<UnkTileEntry_bt>&&>(other.field_0x18)),
          field_0x40(other.field_0x40) {}
};
static_assert(sizeof(UnkTileInfo_l7615e8) == 0x48, "UnkTileInfo_l7615e8 layout");
