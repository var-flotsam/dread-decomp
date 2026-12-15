// CWaterNozzleComponent's unit (tools/tu_map.py unit 1352): fn_71008a1fac updates the nozzle. While it is
// active it lifts the owner's bone-control entry to the target's water line and ends the effect once its
// timer runs out; when the target's water level is near zero it switches the state machine to state 3.
// Names and layouts are placeholders.
#include "base/CountedRef.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCharClassLiquidPoolComponent.h"
#include "game/UnkCountedWater_b51.h"
#include "game/UnkEntityBox.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU399.h"
#include "game/UnkTU437.h"
#include "game/UnkTimelineComponent.h"
#include "game/UnkWaterEntry_b57.h"
#include "game/UnkWaterSub_b57.h"
#include "game/UnkXformNode.h"
#include "game/animtree/CAnimTreeControl.h"
#include "game/animtree/CBoneControl.h"
#include "base/UnkDestructors.h"
#include "types.h"

using UnkRef = base::UnkRefPtrMember;

struct UnkEntityBounds;
struct UnkLegNode;
void* fn_71008a1ed0(void* target);
base::math::Matrix44 fn_71000793c0(const base::math::Vector3& translation, const base::math::Vector3& angle);
extern u64 g_unk_710164af50;
extern u64 g_unk_710164af68;
extern char g_unk_717272dc00[];

struct UnkNozzleTunable_l8a1fac {
    u8 pad_0x0[0x24];
    f32 duration;  // 0x24
};
extern UnkNozzleTunable_l8a1fac g_unk_717272dba8;

struct UnkNozzleTarget_l8a1fac {
    u8 pad_0x0[0x54];
    f32 y;  // 0x54
};

struct UnkNozzleOwner_l8a1fac {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x220 - 0x94];
    UnkWaterSub_b57* field_0x220;
};
static_assert(__builtin_offsetof(UnkNozzleOwner_l8a1fac, field_0x220) == 0x220, "layout");

struct UnkNozzleMachine_l8a1fac;

struct UnkNozzleState_l8a1fac {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void Enter(u32 previous_id);  // 0x10
    virtual void Exit(u32 next_id);       // 0x18
    UnkNozzleMachine_l8a1fac* machine;    // 0x8
    u32 id;                               // 0x10
};

struct UnkNozzleMachine_l8a1fac {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void OnEnter(UnkNozzleState_l8a1fac* previous, UnkNozzleState_l8a1fac* state);  // 0x20
    virtual void OnExit(UnkNozzleState_l8a1fac* current, UnkNozzleState_l8a1fac* state);    // 0x28
    void* owner;                                                                             // 0x8
    UnkNozzleState_l8a1fac* current;                                                         // 0x10
    UnkNozzleState_l8a1fac* previous;                                                        // 0x18
    u32 count;                                                                               // 0x20
    u32 states[0x20];                                                                        // 0x24
    u32 mode;     // 0xa4
    bool locked;  // 0xa8
    u8 pad_0xa9[0xb0 - 0xa9];

    UnkNozzleState_l8a1fac** States() { return reinterpret_cast<UnkNozzleState_l8a1fac**>(states); }

    UnkNozzleState_l8a1fac* Find(u32 id) {
        UnkNozzleState_l8a1fac** end = States() + count;
        for (UnkNozzleState_l8a1fac** p = States(); p != end; ++p)
            if ((*p)->id == id)
                return *p;
        return nullptr;
    }

    // Switches to the state with this id unless the machine is in it already.
    void SwitchTo(u32 id) {
        if (current && current->id == id)
            return;
        UnkNozzleState_l8a1fac* state = Find(id);
        if (!state)
            return;
        if (current)
            current->Exit(id);
        OnExit(current, state);
        UnkNozzleState_l8a1fac* old = current;
        previous = old;
        current = state;
        state->Enter(old ? old->id : 5);
        OnEnter(previous, state);
    }
};
static_assert(sizeof(UnkNozzleMachine_l8a1fac) == 0xb0, "layout");

struct UnkWaterNozzleUpdate_l8a1fac {
    u8 pad_0x0[0x30];
    UnkNozzleOwner_l8a1fac* owner;  // 0x30
    u8 pad_0x38[0x8];
    UnkNozzleMachine_l8a1fac machine;  // 0x40
    u8 pad_0xf0[0x2b8 - 0xf0];
    u8 source[0x28];               // 0x2b8
    u32 state;                     // 0x2e0
    u32 pad_0x2e4;
    base::CountedRef handle;       // 0x2e8
    u8 pad_0x2f0[0x2f9 - 0x2f0];
    bool active;                   // 0x2f9
    u8 pad_0x2fa[2];
    f32 timer;                     // 0x2fc
};
static_assert(__builtin_offsetof(UnkWaterNozzleUpdate_l8a1fac, timer) == 0x2fc, "layout");

// Resolves the handle if it is still pending.
static inline void Resolve(UnkWaterNozzleUpdate_l8a1fac* self) {
    if (self->state == 1) {
        {
            UnkRef fresh = fn_7100353be8(self->source);
            fn_710031d208(&self->handle, reinterpret_cast<const base::CountedRef*>(&fresh));
        }
        self->state = 2;
    }
}

// The target, resolving the handle first if it is still pending.
static inline UnkNozzleTarget_l8a1fac* Target(UnkWaterNozzleUpdate_l8a1fac* self) {
    Resolve(self);
    auto* c = static_cast<UnkCountedWater_b51*>(self->handle.ptr);
    return static_cast<UnkNozzleTarget_l8a1fac*>(c ? c->field_0x10 : nullptr);
}

// Lifts the owner's bone-control entry to the target's water line.
static void Follow(UnkWaterNozzleUpdate_l8a1fac* self, void* water) {
    UnkEntityBox box = fn_7100d7bc70(reinterpret_cast<const UnkEntityBounds*>(Target(self)));
    f32 fraction = fn_7100902abc(water);
    f32 top = box.max.y;
    f32 bottom = box.min.y;
    f32 height = fraction * (top - bottom);
    Resolve(self);
    f32 level = height + static_cast<UnkNozzleTarget_l8a1fac*>(
                             static_cast<UnkCountedWater_b51*>(self->handle.ptr)->field_0x10)->y;
    UnkNozzleOwner_l8a1fac* owner = self->owner;
    base::math::Vector3 pos(owner->xform.m[0][3], level, owner->xform.m[2][3]);
    if (!owner->field_0x220)
        return;
    UnkWaterEntry_b57* e =
        reinterpret_cast<UnkWaterEntry_b57*>(fn_71002d57ac(owner->field_0x220->field_0x40, g_unk_717272dc00));
    if (!e)
        return;
    if (!fn_710009d50c(e->vf_0x0(), fn_71002e2544()))
        return;
    char* entry = reinterpret_cast<char*>(e);
    fn_71002d60c4(reinterpret_cast<UnkLegNode*>(entry), 1.0f);
    base::math::Vector3 angle = owner->xform.GetAngle();
    base::math::Matrix44 offset = fn_71000793c0(pos, angle);
    fn_71002e28d0(entry, reinterpret_cast<char*>(&offset));
}

void fn_71008a1fac(UnkWaterNozzleUpdate_l8a1fac* self, f32 dt) {
    if (self->active) {
        if (self->timer >= g_unk_717272dba8.duration) {
            fn_7100d7c94c(reinterpret_cast<UnkActor*>(self->owner), &g_unk_710164af50);
            fn_7100d7c828(reinterpret_cast<UnkActor*>(self->owner), &g_unk_710164af68, false);
            self->timer = 0.0f;
            self->active = false;
        } else {
            if (Target(self)) {
                if (void* water = fn_71008a1ed0(Target(self)))
                    Follow(self, water);
            }
            self->timer += dt;
        }
    }

    if (!Target(self))
        return;
    void* water = fn_71008a1ed0(Target(self));
    if (!water)
        return;
    f32 level = fn_7100902abc(water);
    if (level + 0.001f >= 0.0f && level - 0.001f <= 0.0f) {
        UnkNozzleMachine_l8a1fac* m = &self->machine;
        m->mode = 3;
        if (!m->locked) {
            m->SwitchTo(3);
            m->mode = 5;
        }
    }
}
