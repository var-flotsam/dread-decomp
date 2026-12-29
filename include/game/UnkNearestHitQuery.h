#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/UnkTU365.h"
#include "types.h"

// A collision query's callback object: the closest hit so far and the query's origin.
template <class Hit>
struct UnkNearestHitQuery {  // vtable g_unk_7101a20fa8, its base's g_unk_7101a20ed8
    void** vtable;
    Hit hit;
    bool field_0x50;
    u32 field_0x54;
    base::math::CVector3D origin;
    u64 field_0x68;

    explicit UnkNearestHitQuery(const base::math::CVector3D& o) {
        static_assert(sizeof(Hit) == 0x48, "UnkNearestHitQuery layout");
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkNearestHitQuery() { vtable = g_unk_7101a20ed8 + 2; }
};
