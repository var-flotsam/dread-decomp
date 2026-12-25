#pragma once

// A billboard's render item: the picture it was loaded with, its toggle and its settings. Made by
// fn_7100729eac and pooled by CCharClassBillboardComponent's unit (fn_710072fe60).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "types.h"

namespace base {
namespace core {
class CAsset;
}
}

struct UnkBillboardSettings_l72fe60 {
    u8 pad_0x0[0x1dc];
    u32 min_level;  // 0x1dc
};

struct UnkBillboardItem_l72fe60 {
    u8 pad_0x0[0x8];
    base::core::CAsset* asset;  // 0x8
    u8 pad_0x10[0x8];
    u8 toggle[0x110];  // 0x18, an UnkToggle
    UnkBillboardSettings_l72fe60* settings;  // 0x128
};
static_assert(__builtin_offsetof(UnkBillboardItem_l72fe60, settings) == 0x128, "layout");

struct UnkBillboardComponent_l72fe60;
// Takes an item showing `path` at a usable level out of the pool.
UnkBillboardItem_l72fe60* fn_710072fe60(UnkBillboardComponent_l72fe60* self, u32 level,
                                        const base::global::CFilePathStrId* path);
