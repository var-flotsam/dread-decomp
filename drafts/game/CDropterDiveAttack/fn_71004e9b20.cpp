// CDropterDiveAttack's unit: switches the attack to a new state (+0x64), sending the owner's character class
// the animation action of that state; the states with a direction (1, 2) also hand the owner's movement block
// a kind-5 parameter block. Names and layouts are placeholders.
#include "base/math/Matrix44.h"
#include "game/UnkActor.h"
#include "game/UnkTU1730.h"
#include "game_s2/UnkParams.h"
#include "../../../src/game_s2/UnkSpitSend.h"
#include "types.h"

struct UnkVec2_l4e9b20 {
    f32 x;
    f32 y;
};

struct UnkDiveAI_l4e9b20;
struct UnkDiveAIVtbl_l4e9b20 {
    void* pad_0x0[0xa3];
    void (*field_0x518)(UnkDiveAI_l4e9b20* self);
};
struct UnkDiveAI_l4e9b20 {
    UnkDiveAIVtbl_l4e9b20* vtable;
};

struct UnkDiveAttack_l4e9b20 {
    u8 pad_0x0[0x8];
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x24];
    f32 field_0x34;
    f32 field_0x38;
    f32 field_0x3c;
    u8 pad_0x40[0xc];
    UnkVec2_l4e9b20 target_xy;  // 0x4c
    f32 target_z;  // 0x54
    u8 pad_0x58[0xc];
    u32 state;  // 0x64
    bool flag;  // 0x68
};

// The kind-5 block with a direction vector.
struct UnkDirParams_l4e9b20 {
    void** vtable;
    UnkVec2_l4e9b20 xy;
    f32 z;
    u8 field_0x14;
    u32 field_0x18;
    u8 field_0x1c;
    alignas(16) u8 field_0x20[16];
    u8 field_0x30;
    u32 field_0x34;
    u8 field_0x39;
    u8 field_0x3b;
    u8 field_0x3d;
};

using base::reflection::UnkReflTypeIdArg;

static inline void SetupParams(UnkDirParams_l4e9b20& p) {
    p.vtable = g_unk_7101a25b10 + 2;
    p.field_0x14 = 1;
    p.field_0x18 = 0;
    p.field_0x1c = 1;
    __builtin_memset(p.field_0x20, 0, 16);
    p.field_0x30 = 0;
    p.field_0x34 = 5;
    p.field_0x39 = 0;
    p.field_0x3b = 0;
    p.field_0x3d = 0;
}

void fn_71004e9b20(UnkDiveAttack_l4e9b20* self, u32 state, bool onlyIfChanged) {
    if (onlyIfChanged && self->state == state)
        return;
    self->state = state;
    void* animation = self->owner->field_0x220;
    switch (state) {
        // Declared before the first case label: no lifetime markers, so each keeps a slot of its own.
        UnkReflTypeIdArg mode0;
        UnkDirParams_l4e9b20 params;
        UnkReflTypeIdArg mask0, mode1, mask1, mode2b, mask2b, mode2a, mask2a, mode3, mask3;
    case 0:
        mode0.id = 0;
        mask0.id = base::global::timeline::AllLayers().bits;
        CAnimationComponent_SendActionToTrack(animation, 0xa4dcb5d1eacce1d8, 0xf4061ff25a2163d6, &mode0,
                                              &g_action_blend_time_default, &g_anim_time_ref_start, &mask0);
        return;
    case 1:
        params.xy = self->target_xy;
        params.z = self->target_z;
        SetupParams(params);
        fn_71006f4b0c(self->owner->field_0x298, &params, 1);
        mode1.id = 0;
        mask1.id = base::global::timeline::AllLayers().bits;
        CAnimationComponent_SendActionToTrack(animation, 0xe2fc8e7f4b5bcc27, 0xf4061ff25a2163d6, &mode1,
                                              &g_action_blend_time_default, &g_anim_time_ref_start, &mask1);
        self->field_0x34 = self->owner->field_0x44;
        self->field_0x38 = self->owner->field_0x54;
        self->field_0x3c = self->owner->field_0x64;
        return;
    case 2:
        if (!self->flag) {
            mode2a.id = 0;
            mask2a.id = base::global::timeline::AllLayers().bits;
            CAnimationComponent_SendActionToTrack(animation, 0x786c27607cd83bc5, 0xf4061ff25a2163d6, &mode2a,
                                                  &g_action_blend_time_default, &g_anim_time_ref_start, &mask2a);
        } else {
            mode2b.id = 0;
            mask2b.id = base::global::timeline::AllLayers().bits;
            CAnimationComponent_SendActionToTrack(animation, 0x57283d1470fff249, 0xf4061ff25a2163d6, &mode2b,
                                                  &g_action_blend_time_default, &g_anim_time_ref_start, &mask2b);
        }
        {
            UnkDiveAI_l4e9b20* ai = static_cast<UnkDiveAI_l4e9b20*>(self->owner->field_0x240);
            ai->vtable->field_0x518(ai);
            f32 vz = (fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(&self->owner->field_0x38))).m[2];
            params.xy.x = (vz > 0.0f) - (vz < 0.0f);
        }
        params.xy.y = 0.0f;
        params.z = 0.0f;
        SetupParams(params);
        fn_71006f4b0c(self->owner->field_0x298, &params, 1);
        return;
    case 3:
        mode3.id = 2;
        mask3.id = base::global::timeline::AllLayers().bits;
        CAnimationComponent_SendActionToTrack(animation, 0xe2ea001660c8ac66, 0xf4061ff25a2163d6, &mode3,
                                              &g_action_blend_time_default, &g_anim_time_ref_start, &mask3);
        return;
    }
}
