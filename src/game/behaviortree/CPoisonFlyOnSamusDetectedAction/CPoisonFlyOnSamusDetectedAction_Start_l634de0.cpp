// behaviortree::CPoisonFlyOnSamusDetectedAction unit: the start. Turns the owner's navigation towards the target,
// then sends a reaction animation picked by whether the owner is the registry's closest one and already faces
// that side, or rolls a new delay.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdlib.h>
#include "base/global/CRntVector.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkManager_71726af468.h"
#include "game/behaviortree/CBehavior.h"
#include "game_s2/UnkParams.h"
#include "reflected/behaviortree/CPoisonFlyOnSamusDetectedAction.h"
#include "types.h"

extern f32 g_unk_7101a58110;
extern f32 g_unk_7101a58114;

struct UnkClosestActor_b67a4;
struct UnkClosestRegistry_b67a4;
UnkClosestActor_b67a4* fn_710063c1f4(UnkClosestRegistry_b67a4* self, const UnkClosestActor_b67a4* ref,
                                     bool onlyFlagged);

struct UnkPoisonFlyParams_l634de0 {
    void** vtable;
    f32 dir_x;
    f32 dir_y;
    f32 dir_z;
    u8 dir_set;
    u8 pad_0x15[3];
    u32 field_0x18;
    u8 field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20[2];
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;
    u8 pad_0x38;
    u8 field_0x39;
    u8 pad_0x3a;
    u8 field_0x3b;
    u8 pad_0x3c;
    u8 field_0x3d;
};

struct UnkPoisonFlyAI_l634de0 {
    u8 pad_0x0[0x1220];
    bool field_0x1220;
};

struct UnkPoisonFlyDetected_l634de0;

static inline UnkActor* ActorOf(const behaviortree::CPoisonFlyOnSamusDetectedAction* self) {
    return reinterpret_cast<UnkActor*>(self->entity);
}

static inline f32 Sign(f32 v) { return (v > 0.0f) - (v < 0.0f); }

static inline UnkManager_71726af468* Manager() {
    if (!g_unk_71726af468) {
        UnkManager_71726af468* manager = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(manager);
        g_unk_71726af468 = manager;
    }
    return g_unk_71726af468;
}

// Turns the navigation component towards `side` (-1, 0 or 1 along x).
static inline void Face(void* nav, f32 side) {
    UnkPoisonFlyParams_l634de0 params;
    params.dir_x = side;
    params.field_0x20[0] = 0;
    params.field_0x20[1] = 0;
    params.field_0x30 = 0;
    params.field_0x1c = 0;
    params.vtable = g_unk_7101a25b10 + 2;
    params.field_0x39 = 0;
    params.field_0x3b = 0;
    params.field_0x3d = 0;
    params.field_0x34 = 5;
    params.dir_y = 0.0f;
    params.dir_z = 0.0f;
    params.dir_set = 1;
    fn_71006f4b0c(nav, &params, 1);
}

void fn_7100634de0(UnkPoisonFlyDetected_l634de0* self_) {
    auto* self = reinterpret_cast<behaviortree::CPoisonFlyOnSamusDetectedAction*>(self_);
    fn_7100394bd0(reinterpret_cast<UnkStruct_0x68*>(self));
    UnkActor* target = fn_7100d7c990(ActorOf(self));
    f32 side = Sign(target->field_0x44 - ActorOf(self)->field_0x44);
    Face(ActorOf(self)->field_0x298, side);
    void* animation = ActorOf(self)->field_0x220;
    f32 facing = Sign(fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(ActorOf(self)->field_0x38)).m[2]);
    UnkActor* owner = ActorOf(self);
    if (owner == reinterpret_cast<UnkActor*>(fn_710063c1f4(
                     reinterpret_cast<UnkClosestRegistry_b67a4*>(Manager()->field_0x80),
                     reinterpret_cast<const UnkClosestActor_b67a4*>(target), true))) {
        if (facing == side) {
            self->field_0x30 = 0x5e8166aba0571043;
            UnkSendAction(animation, 0x5e8166aba0571043, 0xf4061ff25a2163d6, 0, g_action_blend_time_default, g_anim_time_ref_start,
                          base::global::timeline::AllLayers().bits);
        } else {
            self->field_0x30 = 0x0f844a14fa1bf449;
            if (fn_710117b348(static_cast<UnkAnimationComponent*>(animation), fn_7100d2b3a8())) {
                UnkSendAction(animation, 0x0f844a14fa1bf449, 0xf4061ff25a2163d6, 0, g_action_blend_time_zero, g_anim_time_ref_from_playing_fraction,
                          base::global::timeline::AllLayers().bits);
            } else {
                UnkSendAction(animation, 0x0f844a14fa1bf449, 0xf4061ff25a2163d6, 0, g_action_blend_time_default, g_anim_time_ref_start,
                          base::global::timeline::AllLayers().bits);
            }
        }
    } else if (!static_cast<UnkPoisonFlyAI_l634de0*>(ActorOf(self)->field_0x240)->field_0x1220) {
        f32 base_delay = g_unk_7101a58110;
        f32 range = g_unk_7101a58114;
        f32 roll = (f32)((rand() & 0x7fff) * (1.0 / 32767.0));
        self->field_0x2c = base_delay + ((range + range) * roll - range);
    } else if (facing == side) {
        self->field_0x30 = 0x1720955b012a5867;
        UnkSendAction(animation, 0x1720955b012a5867, 0xf4061ff25a2163d6, 0, g_action_blend_time_default, g_anim_time_ref_start,
                          base::global::timeline::AllLayers().bits);
    } else {
        self->field_0x30 = 0x1e4b917f54b4f6f2;
        if (fn_710117b348(static_cast<UnkAnimationComponent*>(animation), fn_7100d2b3a8())) {
            UnkSendAction(animation, 0x1e4b917f54b4f6f2, 0xf4061ff25a2163d6, 0, g_action_blend_time_zero, g_anim_time_ref_from_playing_fraction,
                          base::global::timeline::AllLayers().bits);
        } else {
            UnkSendAction(animation, 0x1e4b917f54b4f6f2, 0xf4061ff25a2163d6, 0, g_action_blend_time_default, g_anim_time_ref_start,
                          base::global::timeline::AllLayers().bits);
        }
    }
}
