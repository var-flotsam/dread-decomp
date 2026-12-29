#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkRecord.h"
#include "types.h"

// A packed list of records (0x48 bytes each) after its count.
struct __attribute__((packed)) UnkHitRecordList {
    void** vtable;
    u32 field_0x8;
    UnkRecord field_0xc[1];
};
static_assert(__builtin_offsetof(UnkHitRecordList, field_0xc) == 0xc, "UnkHitRecordList layout");
