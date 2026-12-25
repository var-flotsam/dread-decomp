// CChozombieFXComponent's unit (tools/tu_map.py unit 1270): the update. Counts down each of the ten
// trails that is running and, when one runs out, stops its model, marks it idle and resets its delay and
// direction, then hands over to fn_7100807998.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/FixedVector.h"
#include "base/math/CVector.h"
#include "base/math/UnkZeroVector3.h"
#include "game/CComponent.h"
#include "game/UnkTU127.h"
#include "game/UnkTU55.h"
#include "types.h"

// One of the component's ten trails.
struct UnkChozombieTrail_l807530 {
    UnkModel* model;
    base::math::CVector3D field_0x8;
    base::math::CVector3D field_0x14;
    base::math::CVector2D direction;  // 0x20
    f32 timer;                        // 0x28
    u8 pad_0x2c[4];
    u64 field_0x30;
    bool idle;  // 0x38
    u8 pad_0x39[7];

    UnkChozombieTrail_l807530()
        : model(nullptr),
          field_0x8{g_unk_710164779c.x, g_unk_710164779c.y, g_unk_710164779c.z},
          field_0x14{g_unk_710164779c.x, g_unk_710164779c.y, g_unk_710164779c.z},
          direction{g_unk_7101647780.x, g_unk_7101647780.y},
          timer(0.0f), field_0x30(0), idle(true) {}
};
static_assert(sizeof(UnkChozombieTrail_l807530) == 0x40, "layout");

struct UnkChozombieFxData_l807530 {
    u8 pad_0x0[0x70];
    f32 delay;  // 0x70
};

struct UnkChozombieFX_l807530 {
    u8 pad_0x0[0x10];
    UnkChozombieFxData_l807530* data;  // 0x10
    u8 pad_0x18[0x50 - 0x18];
    base::FixedVector<UnkChozombieTrail_l807530, 10> trails;  // 0x50
};
static_assert(__builtin_offsetof(UnkChozombieFX_l807530, trails) == 0x50, "layout");

struct UnkChozombieFX_l807998;
void fn_7100807998(UnkChozombieFX_l807998* self);

void fn_7100807530(UnkChozombieFX_l807530* self, f32 dt) {
    fn_71010c424c(reinterpret_cast<UnkParent*>(self));
    for (u32 i = 0; i < 10; ++i) {
        if (self->trails.At(i).idle)
            continue;
        self->trails.At(i).timer -= dt;
        if (!(self->trails.At(i).timer <= 0.0f))
            continue;
        fn_71001436a0(self->trails.At(i).model, 0);
        fn_710014364c(self->trails.At(i).model, 0);
        self->trails.At(i).idle = true;
        self->trails.At(i).timer = self->data->delay;
        self->trails.At(i).field_0x30 = 0;
        fn_710007b444(&self->trails.At(i).direction, reinterpret_cast<const UnkVec3*>(&g_unk_710164779c));
    }
    fn_7100807998(reinterpret_cast<UnkChozombieFX_l807998*>(self));
}
