#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkTUInit.h"
#include "types.h"

// The data of CDemolitionBlockLifeComponent's unit (its statics, merged into one block), g_unk_7172730d30.
struct UnkDemolitionBlockLifeTU {
    UnkTUHeader header;
    base::global::CStrId destroyed;               // 0x18
    base::global::CStrId explosion;               // 0x20
    base::global::CStrId material;                // 0x28
    base::global::CFilePathStrId dissolve_fx;     // 0x30
    u64 field_0x38;
    base::global::CRntString phase_one_two_sound;  // 0x40
    base::global::CRntString phase_one_one_sound;  // 0x70
    base::global::CRntString phase_two_one_sound;  // 0xa0
    UnkReflType type;  // 0xd0
};
static_assert(__builtin_offsetof(UnkDemolitionBlockLifeTU, phase_one_two_sound) == 0x40, "layout");
static_assert(__builtin_offsetof(UnkDemolitionBlockLifeTU, type) == 0xd0, "layout");
