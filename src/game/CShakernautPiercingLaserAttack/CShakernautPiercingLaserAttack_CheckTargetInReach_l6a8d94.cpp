// CShakernautPiercingLaserAttack: whether the target is in front of the actor and, in a given state,
// its height lies within a window around the movement's limit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/CEnemyMovement.h"
#include "game/UnkActor.h"
#include "game/UnkActorPosition.h"
#include "game/UnkTU2523.h"
#include "types.h"

struct UnkPiercingState {
    u8 pad_0x0[0x10];
    s32 field_0x10;
};

struct UnkPiercingHolder {
    u8 pad_0x0[0x2d08];
    UnkPiercingState* field_0x2d08;
};

struct UnkPiercingMovement {
    u8 pad_0x0[0x978];
    f32 limit;
};

struct UnkPiercingAttack {
    u8 pad_0x0[8];
    UnkActor* actor;
};

bool fn_71006a8d94(UnkPiercingAttack* self) {
    UnkActor* target = fn_7100d7c990(self->actor);
    const base::math::Matrix44& tm = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(target->field_0x38));
    f32 tx = tm.m[2];
    f32 ty = tm.m[6];
    f32 tz = tm.m[10];
    const base::math::Matrix44& m = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->actor->field_0x38));
    f32 m8 = m.m[2];
    f32 m18 = m.m[6];
    f32 m28 = m.m[10];
    f32 dot = tx * m8 + ty * m18 + tz * m28;
    if (dot < 0.0f) {
        UnkPiercingHolder* holder = static_cast<UnkPiercingHolder*>(target->field_0x208);
        if (holder && holder->field_0x2d08 && holder->field_0x2d08->field_0x10 == 3) {
            UnkPiercingMovement* movement = static_cast<UnkPiercingMovement*>(self->actor->field_0x218);
            if (fn_71010cc3a4(movement) == 1) {
                f32 limit = movement->limit;
                UnkActorPosition pos = fn_7100d7b7a8(target);
                f32 y = pos.y;
                f32 lo = limit - 50.0f;
                f32 hi = limit + 50.0f;
                if (lo <= y && hi >= y)
                    return true;
            }
        }
    }
    return false;
}
