#pragma once
// The request CSamusAirMovementState builds (fn_71009a609c) and hands on (fn_710098ae04), and the three
// words its movement checks are asked with.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "game/CSamusMagnetGloveMovementState/CParams.h"
#include "types.h"

struct UnkAirRequest_B71a6 {
    void* vtable;
    u8 pad_0x8[0x80 - 0x8];
    base::UnkRefPtrMember ref_0x80;
    base::UnkRefPtrMember ref_0x88;
    u8 pad_0x90[0xa0 - 0x90];
    u64 value;

    UnkAirRequest_B71a6();
    ~UnkAirRequest_B71a6() {
        vtable = reinterpret_cast<char*>(g_unk_7101a874f0) + 0x10;
    }
};

struct UnkAirWords_B71a6 {
    u32 a, b, c;
};

void fn_71009a609c(UnkAirRequest_B71a6* self);
inline UnkAirRequest_B71a6::UnkAirRequest_B71a6() { fn_71009a609c(this); }
