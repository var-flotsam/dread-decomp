#pragma once

// WeaponHit (inferred name; no reflection type, RTTI or string names it): one entry of CWeaponMovement's
// `hits`, the 0x18-byte record of an actor the weapon has hit (tools/tu_map.py unit 1624). fn_7100ac7bec
// appends one per hit: a counted reference to the actor's weak handle and the part it was hit on, the other
// two words at their defaults. fn_7100ac7f08 records the hit that way (through the movement's virtual slot
// 0x2a8) unless the class's bAllowMultipleHitsToSameEntity is set, and fn_7100ac79d8 looks an actor and part
// up in the list. Also what spells the array, base::global::CRntVector<WeaponHit>, as a member.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "types.h"

struct WeakHandle;

struct WeaponHit {
    // 0x0: the actor hit, through its weak handle (a counted reference).
    WeakHandle* actor;
    // 0x8: the part it was hit on: the record index in the actor's collision container (fn_710086427c),
    // the answer of fn_7100ac6ed0 for an actor with parts, or the lowest s32 for neither.
    s32 part;
    s32 field_0xc;   // the lowest s32 when appended; fn_7100ac79d8 compares it with that value
    f32 field_0x10;  // the largest f32 when appended
};
static_assert(sizeof(WeaponHit) == 0x18, "WeaponHit layout");
