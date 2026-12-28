// behaviortree::CAutoolGoToRepairPointAction: updates the action's state machine and, unless state 5 is
// current, sends the owner's navigation the repair point to go to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkUpdatedStateMachine.h"
#include "base/math/Vector3.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::reflection::UnkReflValue;

extern base::reflection::UnkTunable g_tunable_char_class_autool_ai_component;

typedef base::UnkUpdatedStateMachine<base::UnkUpdatedState, 6, 7> UnkRepairMachine_l3c0d3c;

// The parameter block handed to the navigation (the vtable-0x7101a25b38 kind).
struct UnkGoToParams_l3c0d3c {
    void** vtable;
    base::math::Vector3 target;  // 0x8
    bool has_target;          // 0x14
    f32 speed;                // 0x18
    bool has_speed;           // 0x1c
    void* context;            // 0x20
    void* callback;           // 0x28
    bool has_callback;        // 0x30
    u8 pad_0x31[0x3];
    u32 field_0x34;
    u8 pad_0x38[0x4];
    bool field_0x3c;
    u8 pad_0x3d;
    bool field_0x3e;
    u8 pad_0x3f;
    bool field_0x40;
    u8 pad_0x41[0x7];
    u64 field_0x48[2];
    bool field_0x58;
    u8 pad_0x59[0xf];
    bool field_0x68;
    u8 pad_0x69;
    bool field_0x6a;
    u8 pad_0x6b[0x5];
    UnkReflValue value;  // 0x70
    bool field_0x88;

    UnkGoToParams_l3c0d3c() {
        has_callback = false;
        context = nullptr;
        callback = nullptr;
        vtable = g_unk_7101a25b38 + 2;
        value = base::reflection::refl_EmptyValue();
        field_0x3c = false;
        field_0x3e = false;
        field_0x40 = false;
        field_0x68 = false;
        field_0x6a = false;
        field_0x48[0] = 0;
        field_0x48[1] = 0;
        field_0x58 = false;
        field_0x88 = false;
        field_0x34 = 1;
    }
    ~UnkGoToParams_l3c0d3c() {
        vtable = g_unk_7101a25b38 + 2;
        fn_71000a1c60(&value);
    }

    void SetTarget(const base::math::Vector3& point) {
        target = point;
        has_target = true;
    }
    void SetSpeed(f32 value_) {
        speed = value_;
        has_speed = true;
    }
};
static_assert(__builtin_offsetof(UnkGoToParams_l3c0d3c, value) == 0x70, "layout");

// CTunableCharClassAutoolAIComponent's distance a repair point is gone to at full speed from (+0x3c).
struct UnkAutoolTunable_l3c0d3c {
    u8 pad_0x0[0x3c];
    f32 near_distance;
};

struct UnkRepairPoint_l3c0d3c {
    f32 distance;  // 0x0
    u8 pad_0x4[0x4];
    f32 speed;  // 0x8
    u8 pad_0xc[0x4];
    base::math::Vector3 position;  // 0x10
};

struct UnkObject_l3c0d3c {
    virtual const base::reflection::CClass* GetClass();
};

struct UnkAutoolAI_l3c0d3c : UnkObject_l3c0d3c {
    u8 pad_0x8[0x8];
    UnkObject_l3c0d3c* char_class;  // 0x10
    u8 pad_0x18[0x14778 - 0x18];
    UnkRepairPoint_l3c0d3c repair_point;  // 0x14778
};
static_assert(__builtin_offsetof(UnkAutoolAI_l3c0d3c, repair_point) == 0x14778, "layout");

struct UnkNavObject_l3c0d3c {
    u8 pad_0x0[0x10];
    struct {
        u8 pad_0x0[0x10];
        u32 kind;  // 0x10
    }* field_0x10;
};

struct UnkNavTargets_l3c0d3c {
    UnkNavObject_l3c0d3c* field_0x0;
    void* field_0x8;
};

struct UnkNavigation_l3c0d3c {
    u8 pad_0x0[0xb0];
    UnkNavTargets_l3c0d3c* targets;  // 0xb0
};

struct UnkActor_l3c0d3c {
    u8 pad_0x0[0x240];
    UnkObject_l3c0d3c* ai;  // 0x240
    u8 pad_0x248[0x298 - 0x248];
    UnkNavigation_l3c0d3c* navigation;  // 0x298
};

struct UnkGoToRepairPoint_l3c0d3c {
    u8 pad_0x0[0x18];
    UnkActor_l3c0d3c* actor;  // 0x18
    u8 pad_0x20[0x2d0 - 0x20];
    UnkRepairMachine_l3c0d3c machine;  // 0x2d0
};
static_assert(__builtin_offsetof(UnkGoToRepairPoint_l3c0d3c, machine) == 0x2d0, "layout");
static_assert(__builtin_offsetof(UnkGoToRepairPoint_l3c0d3c, machine.busy) == 0x378, "layout");

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
s32 fn_71003c0d3c(UnkGoToRepairPoint_l3c0d3c* self, f32 dt) {
    self->machine.busy = true;
    self->machine.ApplyPending();
    for (u32 repeats = 0; repeats < 10 && self->machine.current; ++repeats) {
        self->machine.current->Update(dt);
        if (self->machine.pending == 7)
            break;
        self->machine.ApplyPending();
    }
    self->machine.busy = false;
    if (self->machine.current && self->machine.current->id == 5)
        return 5;

    UnkObject_l3c0d3c* object = self->actor->ai;
    if (!object)
        return 6;
    bool is_autool = fn_710009d50c(object->GetClass(), fn_71003c2a94());
    UnkAutoolAI_l3c0d3c* ai = is_autool ? static_cast<UnkAutoolAI_l3c0d3c*>(object) : nullptr;
    UnkNavigation_l3c0d3c* navigation = self->actor->navigation;
    if (!is_autool || !navigation)
        return 6;
    // The character class is checked but not used.
    if (UnkObject_l3c0d3c* char_class = ai->char_class)
        fn_710009d50c(char_class->GetClass(), fn_71003c855c());

    UnkNavTargets_l3c0d3c* targets = navigation->targets;
    if (targets->field_0x0 && targets->field_0x0->field_0x10 && targets->field_0x0->field_0x10->kind == 1 &&
        targets->field_0x8) {
        const UnkRepairPoint_l3c0d3c* point = &ai->repair_point;
        UnkGoToParams_l3c0d3c params;
        const base::math::Vector3 position = point->position;
        params.SetTarget(position);
        params.SetSpeed(point->speed);
        f32 near_distance = reinterpret_cast<const UnkAutoolTunable_l3c0d3c*>(&g_tunable_char_class_autool_ai_component)->near_distance;
        if (point->distance <= near_distance)
            params.SetSpeed(0.0f);
        fn_71006f4b0c(self->actor->navigation, &params, 0);
    }
    return 2;
}
