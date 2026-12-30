#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAutsharpAIComponent.h"
#include "game/behaviortree/UnkOptVec3_l5a5b98.h"
#include "types.h"

// Constructing it clears the value and the flag (up to the flag, 13 bytes).
struct UnkOptVec3_71005958b4 : UnkOptVec3_l5a5b98 {
    UnkOptVec3_71005958b4() : UnkOptVec3_l5a5b98() {}
};

// The block fn_71005958b4 and fn_7100596bd0 give to fn_71010c7e6c (vtable g_unk_7101a2e208, 3 at +0x38), with a
// constructor. UnkParams_7101a2e208 (game/UnkParams_7101a2e208.h) is another view.
struct UnkParams_71005958b4 {
    void** vtable;
    u32 field_0x8;
    bool field_0xc;
    u8 pad_0xd[7];
    bool field_0x14;
    UnkOptVec3_71005958b4 field_0x18;
    UnkOptVec3_71005958b4 field_0x28;
    u32 field_0x38;
    bool field_0x3c;
    bool field_0x3d;

    UnkParams_71005958b4() : field_0xc(false), field_0x14(false), field_0x18(), field_0x28() {
        vtable = g_unk_7101a2e208 + 2;
        field_0x3d = false;
        field_0x38 = 3;
    }
};
static_assert(__builtin_offsetof(UnkParams_71005958b4, field_0x38) == 0x38, "UnkParams_71005958b4 layout");
