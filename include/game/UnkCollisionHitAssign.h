#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkCollisionHit_7101a20ed8.h"
#include "game/UnkHitRef_l59aec4.h"

// Copies `from` to `to` unless they are the same hit; the references are assigned out of line (fn_71002a5d1c).
inline void AssignCollisionHit(UnkCollisionHit_7101a20ed8* to, const UnkCollisionHit_7101a20ed8* from) {
    if (to == from)
        return;
    reinterpret_cast<UnkHitRef_l59aec4&>(to->field_0x0) = reinterpret_cast<const UnkHitRef_l59aec4&>(from->field_0x0);
    reinterpret_cast<UnkHitRef_l59aec4&>(to->field_0x8) = reinterpret_cast<const UnkHitRef_l59aec4&>(from->field_0x8);
    to->field_0x10 = from->field_0x10;
    to->point = from->point;
    to->field_0x20 = from->field_0x20;
    to->field_0x2c = from->field_0x2c;
    to->fraction = from->fraction;
    to->field_0x3c = from->field_0x3c;
    to->field_0x40 = from->field_0x40;
}
