#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkRumbleStrId_ovb0083.h"
#include "game/UnkStreamPath.h"
#include "types.h"

// The 0x40-byte block CSoundSystem_PlayOrRestartSound (0x7100108620) plays a sound from; the constructor leaves
// field_0x28 unset. UnkVoiceDesc_lfcdf00 (game/sound/UnkVoiceDesc.h) and UnkSoundDesc_ovb0074
// (src/base/snd/CSoundSystem/CSoundSystem_Groups_ovb0074.cpp) are other views.
struct UnkBlock_7100108620 {
    s32 field_0x0;
    UnkStreamPath path;                                 // 0x8
    UnkRumbleStrId_ovb0083<g_string_pool> field_0x10;
    s32 field_0x18;
    s32 field_0x1c;
    s32 field_0x20;
    u32 field_0x24;
    u32 field_0x28;
    f32 field_0x2c;
    f32 field_0x30;
    f32 field_0x34;
    f32 field_0x38;

    UnkBlock_7100108620()
        : field_0x0(0), path(base::global::CStrId::Empty()), field_0x10(base::global::CStrId::Empty().data),
          field_0x18(1), field_0x1c(0), field_0x20(-1), field_0x24(0), field_0x2c(1.0f), field_0x30(0.0f),
          field_0x34(0.0f), field_0x38(-1.0f) {}
};
static_assert(sizeof(UnkBlock_7100108620) == 0x40, "UnkBlock_7100108620 layout");
