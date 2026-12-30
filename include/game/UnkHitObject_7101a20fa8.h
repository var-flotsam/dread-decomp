#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/UnkSegmentHit_ld5b268.h"
#include "game/UnkTU365.h"
#include "types.h"

// The sweep's callback object: the closest hit so far and the sweep's origin. As game/UnkNearestHitQuery.h's
// UnkNearestHitQuery, with the origin copied whole.
struct UnkHitObject_7101a20fa8 {  // vtable g_unk_7101a20fa8, its base's g_unk_7101a20ed8
    void** vtable;
    UnkHit_ld5b268 hit;  // 0x8
    bool field_0x50;
    u32 field_0x54;
    base::math::CVector3D field_0x58;  // the sweep's origin
    u64 field_0x68;

    explicit UnkHitObject_7101a20fa8(base::math::CVector3D from) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        field_0x58 = from;
        field_0x68 = 0;
    }
    ~UnkHitObject_7101a20fa8() { vtable = g_unk_7101a20ed8 + 2; }
};
