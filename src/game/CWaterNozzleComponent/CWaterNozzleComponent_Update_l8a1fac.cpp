// CWaterNozzleComponent's unit (tools/tu_map.py unit 1352): updates the nozzle. While active it aims the owner's bone
// control at the target's water surface until its timer runs out; an empty water level asks for state 3.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCharClassLiquidPoolComponent.h"
#include "game/CWaterNozzleComponent.h"
#include "game/UnkActor.h"
#include "game/UnkCountedWater_b51.h"
#include "game/UnkEntityBox.h"
#include "game/UnkStateMachineFind.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU399.h"
#include "game/UnkTU437.h"
#include "game/UnkTU54.h"
#include "game/UnkTimelineComponent.h"
#include "game/UnkXformNode.h"
#include "game/animtree/CAnimTreeControl.h"
#include "game/animtree/CBoneControl.h"
#include "types.h"

using UnkRef = base::UnkRefPtrMember;

struct UnkEntityBounds;
extern u64 g_unk_710164af50;
extern u64 g_unk_710164af68;

struct UnkNozzleTunable_l8a1fac {
    u8 pad_0x0[0x24];
    f32 duration;  // 0x24
};
extern UnkNozzleTunable_l8a1fac g_tunable_water_nozzle;

struct UnkNozzleTarget_l8a1fac {
    u8 pad_0x0[0x54];
    f32 y;  // 0x54
};

struct UnkNozzleClass_l8a1fac {
    u8 pad_0x0[0x40];
    void* registry;  // 0x40
};

struct UnkNozzleBone_l8a1fac : base::reflection::ReflectedObject {};

struct UnkNozzleState_l8a1fac {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    s32 id;
};
typedef UnkNozzleState_l8a1fac* __attribute__((aligned(4))) UnkNozzleStatePtr_l8a1fac;

struct UnkNozzleMachine_l8a1fac {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkNozzleState_l8a1fac* previous, UnkNozzleState_l8a1fac* next);
    virtual void vf_0x28(UnkNozzleState_l8a1fac* current, UnkNozzleState_l8a1fac* next);

    u64 field_0x8;
    UnkNozzleState_l8a1fac* current;
    UnkNozzleState_l8a1fac* previous;
    u32 count;
    UnkNozzleStatePtr_l8a1fac states[16];
    s32 pending;
    bool busy;

    void RequestState(s32 id) {
        pending = id;
        if (busy)
            return;
        UnkNozzleState_l8a1fac* cur = current;
        if (!cur || cur->id != id) {
            if (UnkNozzleState_l8a1fac* next = FindStateById(states, count, id)) {
                if (cur) {
                    cur->vf_0x18(id);
                    vf_0x28(current, next);
                }
                previous = current;
                current = next;
                next->vf_0x10(previous ? previous->id : 5);
                vf_0x20(previous, next);
            }
        }
        pending = 5;
    }
};

struct UnkWaterNozzle_l8a1fac {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x8];
    UnkNozzleMachine_l8a1fac machine;  // 0x40
    u8 pad_0xf0[0x2b8 - 0xf0];
    u8 source[0x28];  // 0x2b8
    u32 state;        // 0x2e0
    u32 pad_0x2e4;
    base::CountedRef handle;  // 0x2e8
    u8 pad_0x2f0[0x2f9 - 0x2f0];
    bool active;  // 0x2f9
    u8 pad_0x2fa[2];
    f32 timer;  // 0x2fc
};
static_assert(__builtin_offsetof(UnkWaterNozzle_l8a1fac, machine) == 0x40, "layout");
static_assert(__builtin_offsetof(UnkNozzleMachine_l8a1fac, pending) == 0xa4, "layout");
static_assert(__builtin_offsetof(UnkWaterNozzle_l8a1fac, timer) == 0x2fc, "layout");

// Resolves the handle if it is still pending.
static inline void Resolve(UnkWaterNozzle_l8a1fac* self) {
    if (self->state == 1) {
        {
            UnkRef fresh = fn_7100353be8(self->source);
            fn_710031d208(&self->handle, reinterpret_cast<const base::CountedRef*>(&fresh));
        }
        self->state = 2;
    }
}

// The target, resolving the handle first if it is still pending.
static inline UnkNozzleTarget_l8a1fac* Target(UnkWaterNozzle_l8a1fac* self) {
    Resolve(self);
    auto* c = static_cast<UnkCountedWater_b51*>(self->handle.ptr);
    return static_cast<UnkNozzleTarget_l8a1fac*>(c ? c->field_0x10 : nullptr);
}

// Blends in the owner's bone control and aims it at the water surface.
static inline void Follow(UnkWaterNozzle_l8a1fac* self, void* water) {
    UnkEntityBox box = fn_7100d7bc70(reinterpret_cast<const UnkEntityBounds*>(Target(self)));
    f32 fraction = fn_7100902abc(water);
    f32 top = box.max.y;
    f32 bottom = box.min.y;
    f32 span = fraction * (top - bottom);
    Resolve(self);
    f32 surface = span + static_cast<UnkNozzleTarget_l8a1fac*>(
                             static_cast<UnkCountedWater_b51*>(self->handle.ptr)->field_0x10)->y;
    UnkActor* owner = self->owner;
    base::math::Vector3 pos(owner->field_0x44, surface, owner->field_0x64);
    if (auto* cls = static_cast<UnkNozzleClass_l8a1fac*>(owner->field_0x220)) {
        auto* bone = reinterpret_cast<UnkNozzleBone_l8a1fac*>(fn_71002d57ac(cls->registry, g_unk_717272dc00));
        if (bone && fn_710009d50c(bone->refl_GetDynamicClass(), fn_71002e2544())) {
            fn_71002d60c4(reinterpret_cast<UnkLegNode*>(bone), 1.0f);
            Transform* xf = reinterpret_cast<Transform*>(self->owner->field_0x38);
            base::math::Matrix44 matrix = fn_71000793c0(pos, xf->GetAngle());
            fn_71002e28d0(reinterpret_cast<char*>(bone), reinterpret_cast<char*>(&matrix));
        }
    }
}

void fn_71008a1fac(UnkWaterNozzle_l8a1fac* self, f32 dt) {
    if (self->active) {
        if (!(self->timer >= g_tunable_water_nozzle.duration)) {
            if (Target(self)) {
                if (void* water = fn_71008a1ed0(Target(self)))
                    Follow(self, water);
            }
            self->timer += dt;
        } else {
            fn_7100d7c94c(self->owner, &g_unk_710164af50);
            fn_7100d7c828(self->owner, &g_unk_710164af68, false);
            self->timer = 0.0f;
            self->active = false;
        }
    }

    if (!Target(self))
        return;
    void* water = fn_71008a1ed0(Target(self));
    if (!water)
        return;
    f32 level = fn_7100902abc(water);
    if (!(level + 0.001f >= 0.0f && level - 0.001f <= 0.0f))
        return;
    self->machine.RequestState(3);
}
