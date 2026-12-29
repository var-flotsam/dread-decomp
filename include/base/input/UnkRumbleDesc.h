#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/input/UnkRumblePathId.h"
#include "base/math/UnkZeroVector3.h"
#include "game/UnkRumbleOffset.h"
#include "types.h"

// What a rumble is played from, with its defaults: the object the rumble functions take as UnkRumbleParams.
struct UnkRumbleDesc {
    UnkRumblePathId path;
    u64 field_0x8;
    u32 kind;                // 0x10
    UnkRumbleOffset offset;  // 0x14
    f32 field_0x20[4];
    f32 field_0x30;
    f32 field_0x34;
    f32 field_0x38;
    f32 field_0x3c;
    bool field_0x40;
    bool field_0x41;

    UnkRumbleDesc()
        : path(g_empty_file_path_id), field_0x8(0), kind(0x7fffffff), offset(g_unk_710164779c),
          field_0x20{0.0f, 0.0f, 1.0f, 1.0f}, field_0x30(0.5f), field_0x34(0.0f), field_0x38(0.0f),
          field_0x3c(1.0f), field_0x40(false), field_0x41(false) {}
};
static_assert(sizeof(UnkRumbleDesc) == 0x48, "UnkRumbleDesc layout");
