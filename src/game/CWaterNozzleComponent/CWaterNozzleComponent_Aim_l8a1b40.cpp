// CWaterNozzleComponent's unit (tools/tu_map.py unit 1352): while the water target has a level, compares the
// owner's height plus the nozzle offset with the water surface; below it, the owner's bone control (found in
// its +0x220 character class) is blended in and aimed at the owner's position with the surface height; at the
// surface the owner gets a timeline key instead. A level of 1 asks the state machine at +0x40 for state 4.
// Names and layouts are placeholders.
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
extern u64 g_unk_710164af58;
extern __attribute__((visibility("hidden"))) char g_unk_717272dc00[];

struct UnkNozzleTarget_l8a1b40 {
    u8 pad_0x0[0x54];
    f32 y;  // 0x54
};

struct UnkNozzleOffset_l8a1b40 {
    u8 pad_0x0[0x58];
    f32 height;  // 0x58
};

struct UnkNozzleClass_l8a1b40 {
    u8 pad_0x0[0x40];
    void* registry;  // 0x40
};

struct UnkNozzleBone_l8a1b40 : base::reflection::ReflectedObject {};

struct UnkNozzleState_l8a1b40 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    s32 id;
};
typedef UnkNozzleState_l8a1b40* __attribute__((aligned(4))) UnkNozzleStatePtr_l8a1b40;

struct UnkNozzleMachine_l8a1b40 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkNozzleState_l8a1b40* previous, UnkNozzleState_l8a1b40* next);
    virtual void vf_0x28(UnkNozzleState_l8a1b40* current, UnkNozzleState_l8a1b40* next);

    u64 field_0x8;
    UnkNozzleState_l8a1b40* current;
    UnkNozzleState_l8a1b40* previous;
    u32 count;
    UnkNozzleStatePtr_l8a1b40 states[16];
    s32 pending;
    bool busy;

    void RequestState(s32 id) {
        pending = id;
        if (busy)
            return;
        UnkNozzleState_l8a1b40* cur = current;
        if (!cur || cur->id != id) {
            if (UnkNozzleState_l8a1b40* next = FindStateById(states, count, id)) {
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

struct UnkWaterNozzleU_l8a1b40 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x8];
    UnkNozzleMachine_l8a1b40 machine;  // 0x40
    u8 pad_0xf0[0x2b8 - 0xf0];
    u8 source[0x28];  // 0x2b8
    u32 state;        // 0x2e0
    u32 pad_0x2e4;
    base::CountedRef handle;              // 0x2e8
    UnkNozzleOffset_l8a1b40* offset;      // 0x2f0
};
static_assert(__builtin_offsetof(UnkWaterNozzleU_l8a1b40, machine) == 0x40, "layout");
static_assert(__builtin_offsetof(UnkNozzleMachine_l8a1b40, pending) == 0xa4, "layout");
static_assert(__builtin_offsetof(UnkWaterNozzleU_l8a1b40, offset) == 0x2f0, "layout");

// Resolves the handle if it is still pending.
static inline void Resolve(UnkWaterNozzleU_l8a1b40* self) {
    if (self->state == 1) {
        {
            UnkRef fresh = fn_7100353be8(self->source);
            fn_710031d208(&self->handle, reinterpret_cast<const base::CountedRef*>(&fresh));
        }
        self->state = 2;
    }
}

// The target, resolving the handle first if it is still pending.
static inline UnkNozzleTarget_l8a1b40* Target(UnkWaterNozzleU_l8a1b40* self) {
    Resolve(self);
    auto* c = static_cast<UnkCountedWater_b51*>(self->handle.ptr);
    return static_cast<UnkNozzleTarget_l8a1b40*>(c ? c->field_0x10 : nullptr);
}

void fn_71008a1b40(UnkWaterNozzleU_l8a1b40* self) {
    if (!Target(self))
        return;
    void* water = fn_71008a1ed0(Target(self));
    if (!water)
        return;
    UnkEntityBox box = fn_7100d7bc70(reinterpret_cast<const UnkEntityBounds*>(Target(self)));
    f32 fraction = fn_7100902abc(water);
    f32 top = box.max.y;
    f32 bottom = box.min.y;
    f32 span = fraction * (top - bottom);
    Resolve(self);
    UnkActor* owner = self->owner;
    f32 surface = span + static_cast<UnkNozzleTarget_l8a1b40*>(
                             static_cast<UnkCountedWater_b51*>(self->handle.ptr)->field_0x10)->y;
    base::math::Vector3 pos(owner->field_0x44, surface, owner->field_0x64);
    if (!(owner->field_0x54 + self->offset->height <= surface)) {
        if (auto* cls = static_cast<UnkNozzleClass_l8a1b40*>(owner->field_0x220)) {
            auto* bone = reinterpret_cast<UnkNozzleBone_l8a1b40*>(fn_71002d57ac(cls->registry, g_unk_717272dc00));
            if (bone && fn_710009d50c(bone->refl_GetDynamicClass(), fn_71002e2544())) {
                fn_71002d60c4(reinterpret_cast<UnkLegNode*>(bone), 1.0f);
                Transform* xf = reinterpret_cast<Transform*>(self->owner->field_0x38);
                base::math::Matrix44 matrix = fn_71000793c0(pos, xf->GetAngle());
                fn_71002e28d0(reinterpret_cast<char*>(bone), reinterpret_cast<char*>(&matrix));
            }
        }
    } else {
        fn_7100d7c828(owner, &g_unk_710164af58, false);
    }

    f32 level = fn_7100902abc(water);
    if (!(level + 0.001f >= 1.0f && level - 0.001f <= 1.0f))
        return;
    self->machine.RequestState(4);
}
