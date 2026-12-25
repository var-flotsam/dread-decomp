#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/global/CStrId.h"

// A render layer as the array holds it (game/GUI/UnkGuiRenderLayer.cpp releases it).
struct UnkGuiLayerSlot {
    base::global::CStrId id;
    u32 layer;
    u8 pad_0xc[0xc];
    char* item;
    bool attached;
    u8 pad_0x21[0x1f];
    u32 field_0x40;
};
