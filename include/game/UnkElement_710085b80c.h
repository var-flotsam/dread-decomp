#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/UnkRefObject.h"
#include "types.h"

// An element of the array at +0x348 of CSamusGunComponent, which fn_710085b80c clears: a counted reference and two
// words. Another view of SpinAttackHit (game/GunMembers.h), which does not drop its reference.
struct UnkElement_710085b80c {
    UnkRefObject* ref;
    u64 field_0x8;
    u32 field_0x10;

    ~UnkElement_710085b80c() {
        if (UnkRefObject* p = ref) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};
static_assert(sizeof(UnkElement_710085b80c) == 0x18, "UnkElement_710085b80c layout");
