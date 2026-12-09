// CChozoCommanderHypersparkAttack's unit (tools/tu_map.py): the update. While the owner is a Chozo Commander
// with a target, steps the attack through its stages (wind-up, dash, strike, landing) by sending the owner's
// class action requests, then reports the time left to the effect sink and runs the base update.
// Names and layouts are placeholders.
#include <stdlib.h>

#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/math/Matrix44.h"
#include "base/math/CVector.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CEnemyMovement.h"
#include "game/UnkActor.h"
#include "game/UnkTU2702.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

struct UnkHypersparkTunables_l42d044 {
    u8 pad_0x0[0xfc];
    f32 field_0xfc;  // the wind-up time
    u8 pad_0x100[0x4];
    f32 field_0x104;  // the chance of the second pass
};

struct UnkHypersparkUpdate_l42d044 {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x40];
    UnkHypersparkTunables_l42d044* field_0x50;
    s32 stage;       // 0x58
    f32 timer;       // 0x5c
    u8 pad_0x60[0x8];
    bool field_0x68;
    u8 pad_0x69[3];
    f32 field_0x6c;
    f32 field_0x70;
};

struct UnkHypersparkMover_l42d044 {
    u8 pad_0x0[0xf9];
    u8 field_0xf9;
    u8 pad_0xfa[0x12];
    f32 field_0x10c;
};

struct UnkHypersparkActorSlots_l42d044 {
    u8 pad_0x0[0x298];
    void* field_0x298;
};

struct UnkHypersparkQuery_l42d044 {
    void** vtable;
    base::math::CVector3D field_0x8;
    u8 field_0x14;
    u8 pad_0x15[7];
    u8 field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20;
    u64 field_0x28;
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;
};

struct UnkHypersparkParams_l42d044 {
    void** vtable;
    u8 pad_0x8[4];
    u8 field_0xc;
    u8 pad_0xd[3];
    f32 field_0x10;
    u8 field_0x14;
    u8 pad_0x15[3];
    u8 field_0x18[13];
    u8 pad_0x25[3];
    u8 field_0x28[13];
    u8 pad_0x35[3];
    u32 field_0x38;
    u8 pad_0x3c;
    u8 field_0x3d;
};

struct UnkEffectSink;
void fn_710042bb44(UnkHypersparkUpdate_l42d044* self, f32 dt);
extern const base::math::CVector3D g_unk_7101649458 __attribute__((visibility("hidden")));
extern const base::math::CVector3D g_unk_7101649464 __attribute__((visibility("hidden")));

static inline f32 Sign_l42d044(f32 v) {
    return static_cast<f32>((v > 0.0f) - (v < 0.0f));
}

void fn_710042d044(UnkHypersparkUpdate_l42d044* self, f32 dt) {
    f32 remaining;
    // Declared past a goto (no lifetime markers), so each keeps its own slot.
    goto start;
    base::reflection::UnkReflTypeIdArg mode0, mask0, mode2, mask2, mode4b, mask4b, modeLand, maskLand, mode4a, mask4a;
start:
    auto* component = static_cast<base::reflection::ReflectedObject*>(self->owner->field_0x240);
    bool isCommander = component ? fn_710009d50c(component->refl_GetDynamicClass(), fn_710044e708()) : false;
    auto* ai = isCommander ? component : nullptr;
    void* anim = self->owner->field_0x220;
    void* collision = self->owner->field_0x2a0;
    UnkActor* actor = fn_7100d7c990(self->owner);
    if (ai && anim && collision && actor) {
        remaining = 3.4028235e38f;
        switch (self->stage) {
        case 0:
            self->timer += dt;
            if (!(self->timer >= self->field_0x50->field_0xfc))
                break;
            mode0.id = 1;
            mask0.id = base::global::timeline::AllLayers().bits;
            CAnimationComponent_SendActionToTrack(anim, 0xf31f11c0a5e169be, 0xf4061ff25a2163d6, &mode0, &g_action_blend_time_default,
                                                  &g_anim_time_ref_start, &mask0);
            self->stage = 2;
            if (!self->field_0x68) {
                f32 side = Sign_l42d044(actor->field_0x44 - self->owner->field_0x44);
                f32 facing = Sign_l42d044(fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38)).m[2]);
                f32 distance = __builtin_fabsf(actor->field_0x44 - self->owner->field_0x44);
                if (side == facing && distance >= 800.0f)
                    self->field_0x68 = self->field_0x50->field_0x104 >= static_cast<f32>((rand() & 0x7fff) * (1.0 / 32767.0));
                else
                    self->field_0x68 = false;
            }
            break;
        case 2:
            if (self->field_0x68) {
                if (UnkActor* other = fn_7100d7c990(self->owner)) {
                    auto* mover = reinterpret_cast<UnkHypersparkMover_l42d044*>(other->field_0x200);
                    if (mover && mover->field_0xf9) {
                        f32 edge = other->field_0x44 + (mover->field_0x10c >= 0.0f ? 100.0f : -100.0f);
                        f32 facing = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38)).m[2];
                        f32 x = self->owner->field_0x44;
                        if (facing >= 0.0f ? x > edge : x < edge) {
            mode2.id = 1;
                            mask2.id = base::global::timeline::AllLayers().bits;
                            CAnimationComponent_SendActionToTrack(anim, 0xabe9306520d0ff6d, 0xf4061ff25a2163d6, &mode2,
                                                                  &g_action_blend_time_default, &g_anim_time_ref_start, &mask2);
                            self->stage = 3;
                            self->timer = 0.0f;
                            self->field_0x6c = self->owner->field_0x54;
                            break;
                        }
                    }
                }
            }
            fn_71010fc68c(reinterpret_cast<UnkGoliathAI_b58a3*>(ai), &remaining);
            remaining = remaining - self->field_0x70;
            if (remaining <= 10.0f) {
                remaining = 3.4028235e38f;
            mode4b.id = 1;
                mask4b.id = base::global::timeline::AllLayers().bits;
                CAnimationComponent_SendActionToTrack(anim, 0xa6ff23059a36aeca, 0xf4061ff25a2163d6, &mode4b,
                                                      &g_action_blend_time_default, &g_anim_time_ref_start, &mask4b);
                self->stage = 5;
            }
            break;
        case 4:
            if (self->owner->field_0x54 <= self->field_0x6c + 0.1f) {
                self->stage = 5;
                f32 dx = actor->field_0x44 - self->owner->field_0x44;
                f32 dy = actor->field_0x54 - self->owner->field_0x54;
                f32 dz = actor->field_0x64 - self->owner->field_0x64;
                const base::math::Matrix44& m = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38));
                if (dx * m.m[2] + dy * m.m[6] + dz * m.m[10] < 0.0f) {
                    if (void* nav = reinterpret_cast<UnkHypersparkActorSlots_l42d044*>(self->owner)->field_0x298) {
                        UnkHypersparkQuery_l42d044 query;
                        const base::math::CVector3D& dir = dx > 0.0f ? g_unk_7101649458 : g_unk_7101649464;
                        query.field_0x1c = 0;
                        query.field_0x34 = 0;
                        query.field_0x20 = 0;
                        query.field_0x28 = 0;
                        query.vtable = g_unk_7101a24b58 + 2;
                        query.field_0x30 = 0;
                        query.field_0x8 = dir;
                        query.field_0x14 = 1;
                        fn_71006f4b0c(nav, &query, 1);
                    }
            mode4a.id = 1;
                    mask4a.id = base::global::timeline::AllLayers().bits;
                    CAnimationComponent_SendActionToTrack(anim, 0xd27fd22c5ef48669, 0xf4061ff25a2163d6, &mode4a,
                                                          &g_action_blend_time_default, &g_anim_time_ref_start, &mask4a);
                } else {
            modeLand.id = 1;
                    maskLand.id = base::global::timeline::AllLayers().bits;
                    CAnimationComponent_SendActionToTrack(anim, 0x5c5eb59ac66e2b8d, 0xf4061ff25a2163d6, &modeLand,
                                                          &g_action_blend_time_default, &g_anim_time_ref_start, &maskLand);
                }
            }
            break;
        }
        if (void* sink = self->owner->field_0x218) {
            UnkHypersparkParams_l42d044 params;
            params.field_0xc = 0;
            params.field_0x14 = 1;
            __builtin_memset(params.field_0x18, 0, 13);
            __builtin_memset(params.field_0x28, 0, 13);
            params.vtable = g_unk_7101a2e208 + 2;
            params.field_0x10 = remaining;
            params.field_0x3d = 0;
            params.field_0x38 = 3;
            fn_71010c7e6c(static_cast<UnkEffectSink*>(sink), &params, 0);
        }
    }
    fn_710042bb44(self, dt);
}
