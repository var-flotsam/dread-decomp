// CChozoCommanderAIComponent unit (tools/tu_map.py unit 665): the per-frame update. Faces the animation the
// way the owner looks, advances the timers, runs the boss update, sends the state-2 effect, moves the aim
// values towards the owner's direction, and handles the grab, camera and cooldown checks.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include "../../game_s2/UnkSpitSend.h"
#include "../../game_s7/PropertyBagS7.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CAIAttackComponent.h"
#include "game/CAIManager/CTunableAIManager.h"
#include "game/CAnimationComponent.h"
#include "game/CBossAIComponent.h"
#include "game/CChozoCommanderAIComponent.h"
#include "game/CEnemyMovement.h"
#include "game/CGrabComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkKraidCreatureVec.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkTU2523.h"
#include "game/UnkTimelineComponent.h"
#include "game/behaviortree/CSetAnimDependsOnDirAction.h"
#include "types.h"

using base::global::CStrId;

struct UnkBossAI_l3ae15c;
extern CStrId g_unk_71726c9578 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726c9510[] __attribute__((visibility("hidden")));

static inline UnkManager_71726af468* Manager_l45043c() {
    UnkManager_71726af468* m = g_unk_71726af468;
    if (!m) {
        m = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(m);
        g_unk_71726af468 = m;
    }
    return m;
}

// The block sent to the effect sink (vtable g_unk_7101a24db8).
struct UnkSinkParams_l45043c {
    void** vtable;
    u8 pad_0x8[4];
    u8 field_0xc;
    u8 pad_0xd[7];
    u8 field_0x14;
    u8 pad_0x15[3];
    base::math::CVector3D field_0x18;
    bool field_0x24;
    base::math::CVector3D field_0x28;
    bool field_0x34;
    u32 field_0x38;
    u8 pad_0x3c;
    u8 field_0x3d;
    u8 pad_0x3e;
    u8 field_0x3f;
    u8 pad_0x40;
    u8 field_0x41;
    u8 pad_0x42[2];
    base::math::CVector3D field_0x44;
    bool field_0x50;
    u8 pad_0x51;
    u8 field_0x52;
};

struct UnkCommanderPlayer_l45043c {
    void** vtable;
    u8 pad_0x8[0x198];
    void* current;  // 0x1a0

    void vf_0x178() { reinterpret_cast<void (*)(UnkCommanderPlayer_l45043c*)>(vtable[0x178 / 8])(this); }
};

struct UnkCamLink_l45043c {
    u8 pad_0x0[0x10];
    void* field_0x10;
};

struct UnkCamHolder_l45043c {
    u8 pad_0x0[0x680];
    UnkCamLink_l45043c* field_0x680;
};

struct UnkAnimBag_l45043c {
    u8 pad_0x0[0x80];
    PropertyBag bag;  // 0x80
};

struct UnkCommanderAI_l45043c {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x1140 - 0x38];
    s32 state;  // 0x1140
    u8 pad_0x1144[0x14a28 - 0x1144];
    u8 entry_0x14a28[0x150d0 - 0x14a28];
    u8 entry_0x150d0[0x15d08 - 0x150d0];
    f32 timer_x;  // 0x15d08
    f32 timer_y;
    f32 timer_z;
    f32 cooldown;  // 0x15d14
    u8 pad_0x15d18[0x15ec8 - 0x15d18];
    f32 aim_x;  // 0x15ec8
    f32 aim_y;  // 0x15ecc
};
static_assert(__builtin_offsetof(UnkCommanderAI_l45043c, timer_x) == 0x15d08, "layout");
static_assert(__builtin_offsetof(UnkCommanderAI_l45043c, aim_x) == 0x15ec8, "layout");

static inline f32 FacingZ(UnkActor* owner) {
    return fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(owner->field_0x38)).m[2];
}

void fn_710045043c(UnkCommanderAI_l45043c* self, f32 dt) {
    UnkActor* owner = self->owner;
    void* anim = owner->field_0x220;
    f32 facing = FacingZ(owner);
    u32 side = !(facing >= 0.0f) ? 5 : 4;
    u32 other = !(facing >= 0.0f) ? 4 : 5;
    fn_7101178e08(static_cast<UnkActorTarget*>(anim), side, false, false, -1.0f);
    fn_710117662c(static_cast<UnkActorTarget*>(anim), other, 1, false, false, -1.0f);
    self->timer_x += dt;
    self->timer_y += dt;
    self->timer_z += dt;
    fn_71003ae15c(reinterpret_cast<UnkBossAI_l3ae15c*>(self), dt);

    if (self->state == 2) {
        const CStrId* action = fn_7101177ae8(static_cast<UnkAnimationComponent*>(anim), 0xf4061ff25a2163d6);
        if (*action == g_unk_71726c9578) {
            UnkSinkParams_l45043c params;
            params.field_0xc = 0;
            params.field_0x14 = 0;
            params.field_0x18 = {};
            params.field_0x24 = false;
            params.field_0x28 = {};
            params.field_0x34 = false;
            params.vtable = g_unk_7101a24db8 + 2;
            params.field_0x3d = 0;
            params.field_0x3f = 0;
            params.field_0x41 = 0;
            params.field_0x52 = 0;
            params.field_0x44 = {};
            params.field_0x50 = false;
            params.field_0x38 = 1;
            fn_71010c7e6c(static_cast<UnkEffectSink*>(self->owner->field_0x218), &params, 1);
            base::reflection::UnkReflTypeIdArg value;
            value.id = 2;
            base::reflection::UnkReflTypeIdArg type;
            type.id = base::global::timeline::AllLayers().bits;
            CAnimationComponent_SendActionToTrack(anim, 0xe2ea001660c8ac66, 0xf4061ff25a2163d6, &value,
                                                  &g_action_blend_time_default, &g_anim_time_ref_start, &type);
        }
    }

    UnkKraidCreatureVec dir = fn_7100d7be08(self->owner);
    f32 inv = 1.0f / (sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z) + 0.0001f);
    dir.x = dir.x * inv;
    dir.y = inv * dir.y;
    dir.z = inv * dir.z;
    f32 z = FacingZ(self->owner);
    s32 sign = (z > 0.0f) - (z < 0.0f);
    dir.x *= (f32)sign;
    f32 step = dt * 5.0f;
    // Move the aim values towards the direction by at most `step`.
    if (dir.x > self->aim_x) {
        f32 hi = step + self->aim_x;
        self->aim_x = dir.x < hi ? dir.x : hi;
    } else {
        f32 lo = self->aim_x - step;
        self->aim_x = dir.x > lo ? dir.x : lo;
    }
    if (dir.y > self->aim_y) {
        f32 hi = step + self->aim_y;
        self->aim_y = dir.y < hi ? dir.y : hi;
    } else {
        f32 lo = self->aim_y - step;
        self->aim_y = dir.y > lo ? dir.y : lo;
    }
    PropertyBag* bag = &static_cast<UnkAnimBag_l45043c*>(anim)->bag;
    fn_710033187c(bag, g_unk_71726c9510[1], self->aim_x);
    fn_710033187c(bag, g_unk_71726c9510[0], self->aim_y);

    if (fn_710117ae38(static_cast<UnkAnimationComponent*>(anim), 0x1926dfc8432a8bb9, false)) {
        UnkActor* target = fn_7100d7c990(self->owner);
        UnkCamHolder_l45043c* holder;
        if (!target || !(holder = static_cast<UnkCamHolder_l45043c*>(target->field_0x2b0)) || !holder->field_0x680 ||
            !holder->field_0x680->field_0x10) {
            if (CCameraComponent* cameras = fn_7100defcec(g_unk_7101d47310))
                fn_7100450950(cameras);
        }
    }

    UnkCommanderPlayer_l45043c* player = reinterpret_cast<UnkCommanderPlayer_l45043c*>(self->owner->field_0x278);
    void* current = player ? player->current : nullptr;
    if (fn_7100da9260(Manager_l45043c()) != 0.0f ||
        (fn_7100da9254(Manager_l45043c()) && current == self->entry_0x14a28)) {
        void* grab = self->owner->field_0x260;
        if (grab && !fn_710113d83c(grab)) {
            reinterpret_cast<UnkCommanderPlayer_l45043c*>(self->owner->field_0x278)->vf_0x178();
            fn_7101134420(reinterpret_cast<UnkCommanderPlayer_b67a2*>(self->owner->field_0x278), self->entry_0x150d0, 0,
                          0, nullptr, -1.0f);
            fn_7100da928c(Manager_l45043c());
        }
    }

    if (self->cooldown > 0.0f) {
        self->cooldown -= dt;
        if (self->cooldown <= 0.0f) {
            self->cooldown = 0.0f;
            if (void* timeline = self->owner->field_0x2e8)
                fn_7100a2b7b8(static_cast<UnkTimelineComponent*>(timeline), &g_unk_71016496f0);
        }
    }
}
