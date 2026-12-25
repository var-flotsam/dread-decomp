// CAbilityShinespark's unit: clears the travelling name and the two enum fields when the
// ability is not mid-spark, then plays a feedback (fn_7100df6c78) when the direction's state is
// not in the given mask.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CAbilityShinespark.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "types.h"

struct UnkShinesparkDir_l32a3b4 {
    f32 x;
    f32 y;
    f32 z;
};

struct UnkShinesparkState_l32a3b4 {
    u8 pad_0x0[0x10];
    s32 kind;  // 0x10
};

struct UnkShinespark_l32a3b4 {
    u8 pad_0x0[0x3ac];
    UnkShinesparkDir_l32a3b4 dir;           // 0x3ac
    u8 pad_0x3b8[0x448 - 0x3b8];
    base::global::CStrId name;              // 0x448
    u32 travelling;                         // 0x450
    u32 situation;                          // 0x454
    u8 pad_0x458[0x6b0 - 0x458];
    UnkShinesparkState_l32a3b4* state;      // 0x6b0
};
static_assert(__builtin_offsetof(UnkShinespark_l32a3b4, state) == 0x6b0, "");

namespace base::reflection {
struct ReflectedObject;
}

// A flag set as the ability takes it: the bits, 8-byte aligned.
struct alignas(8) UnkCoolShinesparkMask_ovb0137 {
    u32 bits;
    u8 pad_0x4[0x4];
};

void fn_710032a3b4(base::reflection::ReflectedObject* ability, const UnkCoolShinesparkMask_ovb0137* allowed_a,
                   const UnkCoolShinesparkMask_ovb0137* allowed_b, bool force) {
    UnkShinespark_l32a3b4* self = reinterpret_cast<UnkShinespark_l32a3b4*>(ability);
    const u32* mask = &allowed_a->bits;
    u32 situation = self->situation;
    u32 active = allowed_b->bits & situation;
    UnkShinesparkState_l32a3b4* state = self->state;
    if (!state || state->kind != 4)
        self->name = base::global::CStrId::Empty();

    if (force || (active != 0 && !(self->state && self->state->kind - 3u < 2))) {
        self->travelling = base::reflection::refl_GetZeroValue<0x71726b0940>();
        self->situation = base::reflection::refl_GetZeroValue<0x71726b0950>();
    }
    if (!force) {
        if (active == 0)
            return;
        if (!self->state || self->state->kind != 4)
            return;
    }
    u32 dirState = fn_710032f678(reinterpret_cast<UnkShinespark_b56*>(self),
                                 reinterpret_cast<const UnkDirOut_b56*>(&self->dir));
    if (*mask & (1u << dirState))
        return;
    fn_7100df6c78(g_unk_7101d47310, 1.0f, 0.2f);
}
