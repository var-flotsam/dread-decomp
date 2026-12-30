#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "game_s2/UnkParams.h"
#include "types.h"

// The kind-5 parameter block (vtable g_unk_7101a25b10) with its vector at +0x8 and the bool after it set. UnkParams
// (game_s2/UnkParams.h), UnkParams_7101a25b10 (game/UnkParams_7101a25b10.h), UnkBlock_7101a25b10
// (game/UnkBlock_7101a25b10.h) and, for the first 0x38 bytes, UnkParamsBase_71006f4b0c
// (game_s2/UnkParamsBase_71006f4b0c.h) are other views.
struct UnkParamsVector_71006f4b0c {
    void** vtable;
    base::math::Vector3 field_0x8;
    bool field_0x14;
    u32 field_0x18;
    bool field_0x1c;
    void* field_0x20;
    void* field_0x28;
    bool field_0x30;
    u32 field_0x34;
    bool field_0x38;
    bool field_0x39;
    bool field_0x3a;
    bool field_0x3b;
    bool field_0x3c;
    bool field_0x3d;

    explicit UnkParamsVector_71006f4b0c(const base::math::Vector3& vector) {
        field_0x1c = false;
        field_0x20 = nullptr;
        field_0x28 = nullptr;
        field_0x30 = false;
        vtable = g_unk_7101a25b10 + 2;
        field_0x39 = false;
        field_0x3b = false;
        field_0x3d = false;
        field_0x34 = 5;
        field_0x8 = vector;
        field_0x14 = true;
    }
};
