#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/reflection/UnkReflCast.h"
#include "types.h"

// A CEnemyMovement (fn_71010c74e0 gives its class) as fn_71010cc3a4 takes it. game/UnkEnemyMovement_9a50.h is another
// view.
struct UnkEnemyMovement_71010cc3a4 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x971 - 0x8];
    u8 field_0x971;
    u8 pad_0x972[0x9a0 - 0x972];
    base::math::CVector2D field_0x9a0;
    base::math::CVector2D field_0x9a8;
    u8 pad_0x9b0[0xa0c - 0x9b0];
    u8 field_0xa0c;
};
static_assert(__builtin_offsetof(UnkEnemyMovement_71010cc3a4, field_0xa0c) == 0xa0c, "layout");
