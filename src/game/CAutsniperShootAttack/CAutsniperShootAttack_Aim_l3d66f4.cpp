// CAutsniperShootAttack's unit (tools/tu_map.py unit 576): while the aim angles are in range, asks the AI
// (vf_0x448) whether the shot is clear and either enters state 3 or releases mode 1, then aims at the target.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/UnkZeroVector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAutsniperShootAttack.h"
#include "game/UnkTU2523.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkAutsniperVec3_l3d66f4 {
    u32 x, y, z;
};

struct UnkAutsniperOwner_l3d66f4 {
    u8 pad_0x0[0x240];
    ReflectedObject* ai;  // 0x240, a CAutsniperAIComponent
};

struct UnkAutsniperShootAttack_l3d66f4 {
    void** vtable;
    UnkAutsniperOwner_l3d66f4* owner;  // 0x8
    u8 pad_0x10[0x40];
    u32 state;  // 0x50
    u32 mode;   // 0x54
    u8 field_0x58[0x24];
    UnkAutsniperVec3_l3d66f4 target;  // 0x7c
    u8 pad_0x88[0x28];
    f32 yaw;    // 0xb0
    f32 pitch;  // 0xb4
};
static_assert(__builtin_offsetof(UnkAutsniperShootAttack_l3d66f4, yaw) == 0xb0, "layout");

// The CAutsniperAIComponent fields this function sets.
struct UnkAutsniperAI_l3d66f4 {
    u8 pad_0x0[0x179d];
    u8 field_0x179d;
    u8 pad_0x179e[0x27248 - 0x179e];
    u8 field_0x27248;
};

static inline bool CallVf448_l3d66f4(ReflectedObject* ai, void* out) {
    using Fn = bool (*)(ReflectedObject*, u32, const base::math::CVector2D*, const base::math::CVector2D*, u32, u32,
                        void*, void*);
    return (*reinterpret_cast<Fn**>(ai))[0x448 / 8](ai, 1, &g_unk_7101647780, &g_unk_7101647780, 3, 7, nullptr, out);
}

void fn_71003d66f4(UnkAutsniperShootAttack_l3d66f4* self) {
    UnkAutsniperVec3_l3d66f4 released;
    f32 pitch = self->pitch;
    f32 yaw = self->yaw;
    bool belowMax = !(yaw > 1.83f);
    UnkAutsniperVec3_l3d66f4 aim;
    s32 pitchNearYaw = yaw - 0.01f <= pitch && 0.01f + yaw >= pitch;
    if (!(yaw < -2.36f) && belowMax && pitchNearYaw && CallVf448_l3d66f4(self->owner->ai, self->field_0x58)) {
        if (fn_7100d7bea0(reinterpret_cast<UnkActor*>(self->owner), 1)) {
            if (self->state == 3)
                return;
            self->state = 3;
            ReflectedObject* ai = self->owner->ai;
            UnkAutsniperAI_l3d66f4* found = fn_710009d50c(ai->refl_GetDynamicClass(), fn_71003da2e0())
                                                ? reinterpret_cast<UnkAutsniperAI_l3d66f4*>(ai)
                                                : nullptr;
            found->field_0x27248 = 1;
            reinterpret_cast<UnkAutsniperAI_l3d66f4*>(self->owner->ai)->field_0x179d = 1;
            return;
        }
        if (self->mode == 1 && !(self->state - 4 < 3)) {
            self->mode = 0;
            released.x = self->target.x;
            released.y = self->target.y;
            released.z = self->target.z;
            fn_71003d5450(reinterpret_cast<UnkSelf_71003d5a14*>(self), reinterpret_cast<const UnkVec3_71003d5a14*>(&released), 0);
        }
    }
    aim.x = self->target.x;
    aim.y = self->target.y;
    aim.z = self->target.z;
    fn_71003d5450(reinterpret_cast<UnkSelf_71003d5a14*>(self), reinterpret_cast<const UnkVec3_71003d5a14*>(&aim), 1);
}
