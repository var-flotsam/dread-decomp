#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/StateMachine.h"
#include "types.h"

struct UnkLinkList;

struct UnkObject_7100774b24 {
    u8 pad_0x0[0x30];
    base::StateMachine machine;
    u8 pad_0xe0[0x3f0 - 0xe0];
    s32 field_0x3f0;
    u8 pad_0x3f4[0x500 - 0x3f4];
    u8 field_0x500[0x28];
    u32 field_0x528;
    u8 pad_0x52c[4];
    base::CountedRef field_0x530;
    u8 pad_0x538[0x720 - 0x538];
    UnkLinkList* field_0x720;
    u8 pad_0x728[0x738 - 0x728];
    UnkLinkList* field_0x738;
};
static_assert(__builtin_offsetof(UnkObject_7100774b24, machine) == 0x30, "layout");
static_assert(__builtin_offsetof(UnkObject_7100774b24, field_0x528) == 0x528, "layout");
static_assert(__builtin_offsetof(UnkObject_7100774b24, field_0x720) == 0x720, "layout");
static_assert(__builtin_offsetof(UnkObject_7100774b24, field_0x738) == 0x738, "layout");
