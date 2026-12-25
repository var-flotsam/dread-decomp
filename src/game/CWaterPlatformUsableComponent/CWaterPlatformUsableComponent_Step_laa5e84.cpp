// CWaterPlatformUsableComponent unit (tools/tu_map.py unit 1608): one step of the platform's filling, first to the
// level that breaks the valve, then to the full level: it moves the platform's bone, jolts it at each notch,
// restarts or completes when the time runs out and, when it starts, moves the collider and reports the depth to the
// nav-mesh item.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "../UnkSmRequest_A5_b73.h"
#include "base/UnkTimedCurve.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CNavMeshItemComponent.h"
#include "game/CWaterPlatformUsableComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkMatrix44_7100078c9c.h"
#include "game/UnkTU372.h"
#include "game/UnkTU399.h"
#include "game/UnkWaterEntry_b57.h"
#include "game/UnkWaterLevel_b57.h"
#include "game/UnkWaterSub_b57.h"
#include "game/animtree/CAnimTreeControl.h"
#include "game/animtree/CBoneControl.h"
#include "types.h"

using base::global::CStrId;

void fn_7100aa675c(UnkWaterPlatform2_b0105* self);

struct UnkLegNode;

struct UnkWaterShape_laa6a2c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual base::math::Vector3 GetPosition();  // 0x68
    virtual void SetPosition(const base::math::Vector3& pos);  // 0x70
};

struct UnkWaterCollider_laa6a2c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void Refresh();  // 0x48
    u8 pad_0x8[0x150];
    UnkWaterShape_laa6a2c* shape;  // 0x158
};
static_assert(__builtin_offsetof(UnkWaterCollider_laa6a2c, shape) == 0x158, "layout");

struct UnkWaterOwner_laa6a2c {
    u8 pad_0x0[0x220];
    UnkWaterSub_b57* field_0x220;
    u8 pad_0x228[0x78];
    UnkCollisionContainer* collision;  // 0x2a0
};
static_assert(__builtin_offsetof(UnkWaterOwner_laa6a2c, collision) == 0x2a0, "layout");

struct UnkWaterPlatformStep_laa5e84 {
    u8 pad_0x0[0x30];
    UnkWaterOwner_laa6a2c* owner;  // 0x30
    u8 pad_0x38[0x100 - 0x38];
    UnkSmMachine_A5_b73 machine;  // 0x100
    u8 pad_0x1b0[0x548 - 0x1b0];
    f32 base_level;                   // 0x548
    f32 full_level;                   // 0x54c
    f32 fMetersToBreakValve;          // 0x550: the level at which the valve breaks
    f32 step;                         // 0x554
    f32 fTimeToBreakValve;            // 0x558
    f32 fTimeToFillAfterValveBreaks;  // 0x55c
    u8 pad_0x560[4];
    f32 weight;                       // 0x564
    UnkTimedCurve weight_curve;  // 0x568
    u8 pad_0x5b8[4];
    f32 time_left;      // 0x5bc
    f32 to_next_step;   // 0x5c0
    bool valve_broken;  // 0x5c4
};
static_assert(__builtin_offsetof(UnkWaterPlatformStep_laa5e84, base_level) == 0x548, "layout");
static_assert(__builtin_offsetof(UnkWaterPlatformStep_laa5e84, time_left) == 0x5bc, "layout");

static inline UnkWaterEntry_b57* FindEntry_laa5e84(UnkWaterPlatformStep_laa5e84* self) {
    UnkWaterEntry_b57* e =
        reinterpret_cast<UnkWaterEntry_b57*>(fn_71002d57ac(self->owner->field_0x220->field_0x40, g_unk_71727537e0));
    return e && fn_710009d50c(e->vf_0x0(), fn_71002e2544()) ? e : nullptr;
}

// How far `value` is on the way from `from` to `to`.
static inline f32 Fraction(const f32& value, const f32& from, const f32& to) { return (value - from) / (to - from); }

static inline void Ease(UnkTimedCurve* curve, f32 start, f32 target, f32 duration,
                        const base::global::CRntString& modifiers) {
    fn_7100075f78(start, target, duration, curve, &modifiers);
}

// CLEANUP(steering): barrier: the state machine's state switch, inlined from its header, has one
void fn_7100aa5e84(UnkWaterPlatform_A5_b73* platform, f32 dt, bool start) {
    UnkWaterPlatformStep_laa5e84* self = reinterpret_cast<UnkWaterPlatformStep_laa5e84*>(platform);
    UnkWaterEntry_b57* entry = FindEntry_laa5e84(self);
    f32 level;
    if (self->valve_broken) {
        f32 fraction = Fraction(self->time_left, self->fTimeToFillAfterValveBreaks, 0.0f);
        level = self->fMetersToBreakValve + fraction * (self->full_level - self->fMetersToBreakValve);
    } else {
        f32 fraction = Fraction(self->time_left, self->fTimeToBreakValve, 0.0f);
        level = self->fMetersToBreakValve * fraction;
    }
    f32 depth = level * 100.0f;

    bool at_step = false;
    {
        UnkWaterLevel_b57 current = fn_71002e2958(entry);
        if (self->to_next_step > 0.0f) {
            self->to_next_step -= (depth - current.field_0x1c) * 0.01f;
            at_step = self->to_next_step <= 0.0f;
        }
    }
    if (at_step) {
        // A step is reached: the platform stops on it, with a jolt.
        self->to_next_step = 0.0f;
        f32 step = self->step * 100.0f;
        depth = step * floorf(depth / step + 0.5f);
        Ease(&self->weight_curve, self->weight, 0.2f, 3.0f, base::global::CRntString(g_empty_text));
    } else if (self->step > 0.0f && start) {
        self->to_next_step = self->step - fmodf(depth * 0.01f, self->step);
    }

    fn_71002d60c4(reinterpret_cast<UnkLegNode*>(entry), 1.0f);
    {
        UnkMatrix44_7100078c9c offset = fn_7100078c9c(0.0f, depth, 0.0f);
        fn_71002e28d0(reinterpret_cast<char*>(entry), reinterpret_cast<char*>(&offset));
    }

    self->time_left -= dt;
    if (self->time_left < 0.0f) {
        if (self->valve_broken) {
            fn_7100aa675c(reinterpret_cast<UnkWaterPlatform2_b0105*>(self));
            RequestState_A5_b73<15, 8>(&self->machine, 7);
        } else {
            UnkSendAction(self->owner->field_0x220, 0x3ceab65b924e0ca2, 0x94b6e812cbf3fb75, 0,
                          base::global::timeline::AllLayers().bits);
            self->valve_broken = true;
            self->time_left = self->fTimeToFillAfterValveBreaks;
            self->to_next_step = 0.0f;
        }
    }

    if (!start)
        return;
    if (void* nav = fn_71002b3b84(reinterpret_cast<UnkWeakTarget*>(self->owner))) {
        if (depth > 200.0f)
            fn_71009c0f1c(nav, 0xbc8016e749167192);
        else if (depth > 100.0f)
            fn_71009c0f1c(nav, 0x80c6d533702ab834);
        else if (depth > 0.0f)
            fn_71009c0f1c(nav, 0xd42faca12cfa4939);
    }
    if (at_step)
        return;
    UnkWaterCollider_laa6a2c* collider =
        reinterpret_cast<UnkWaterCollider_laa6a2c*>(fn_71008640a4(self->owner->collision, &g_unk_71727537e8[0]));
    UnkWaterShape_laa6a2c* shape = collider->shape;
    if (shape->GetPosition().y - self->base_level < depth) {
        f32 step = self->step * 100.0f;
        f32 height = step + step * (f32)(s32)(depth / step);
        f32 full = self->full_level * 100.0f;
        height = height < full ? height : full;
        f32 y = self->base_level + (height - 0.1f);
        shape->SetPosition(base::math::Vector3(y * 0.0f, y, y * 0.0f));
        collider->Refresh();
    }
}
