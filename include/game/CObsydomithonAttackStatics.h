#pragma once

// CObsydomithonAttack's unit's statics (tools/tu_map.py unit 945): the two header ids, the animation ids and the
// two sample lists its static initialiser (fn_710062ae30) builds, and the flag fn_7100628720 sets once it has
// filled the lists.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

struct UnkAimSample_b8fb48;

struct UnkObsydomithonAttackStatics {
    u8 done;  // bit 0
    u8 pad_0x1[3];
    u32 field_0x4;
    base::global::CStrId binaries;  // 0x8
    base::global::CStrId sources;   // 0x10
    u8 pad_0x18[8];
    base::global::CStrId field_0x20;  // "relax"
    base::global::CStrId field_0x28;  // "walk_to_charge"
    base::global::CStrId field_0x30;  // "relax_to_charge"
    base::global::CStrId field_0x38;  // "charge_init"
    base::global::CStrId field_0x40;  // "attack_init"
    base::global::CStrId field_0x48;  // "attack_end"
    base::global::CStrId field_0x50;  // "attack_to_relax"
    base::global::CStrId field_0x58;  // "attack_to_relax_turn"
    base::global::CStrId field_0x60;  // "blend_to_relax"
    base::global::CStrId field_0x68;  // "attack_heat"
    base::global::CRntVector<UnkAimSample_b8fb48> closed;  // 0x70
    base::global::CRntVector<UnkAimSample_b8fb48> open;    // 0x98
    u8 field_0xc0[8];
};
static_assert(__builtin_offsetof(UnkObsydomithonAttackStatics, closed) == 0x70, "layout");
static_assert(__builtin_offsetof(UnkObsydomithonAttackStatics, field_0xc0) == 0xc0, "layout");

extern UnkObsydomithonAttackStatics g_unk_71726f8dc8 __attribute__((visibility("hidden")));
