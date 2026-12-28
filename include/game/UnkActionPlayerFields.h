#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkAlternativeActionPlayer.h"
#include "types.h"

struct UnkActionPlayerFields {
    u8 pad_0x0[0x40];
    f32 field_0x40;
    void* rects;  // 0x48
    void* ids;
    u32 count;
    u32 capacity;
    u32 step;
    u32 flags;
    base::IAllocator* allocator;
    void** field_0x70;
    UnkAlternativeActionPlayer* field_0x78;
    void (*field_0x80)(UnkAlternativeActionPlayer*);
    u64 field_0x88;
    u64 field_0x90;
    UnkAlternativeActionPlayer* field_0x98;
    void (*field_0xa0)(UnkAlternativeActionPlayer*);
};
static_assert(__builtin_offsetof(UnkActionPlayerFields, field_0xa0) == 0xa0, "layout");
