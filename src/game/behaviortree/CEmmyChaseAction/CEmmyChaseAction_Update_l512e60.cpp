// behaviortree::CEmmyChaseAction unit (tools/tu_map.py unit 801): the chase's update. Advances the action's
// timers, lets the EMMY's AI follow its target (or give up on it), and once the chase is lost with no id
// left it stores "lost" in the AI's blackboard and leaves with status 5; otherwise status 2.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityShinespark.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CBlackboard.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2547.h"
#include "game/UnkTU811.h"
#include "game/UnkTypedValue.h"
#include "game/behaviortree/CBehavior.h"
#include "game/behaviortree/CEmmyChaseAction.h"
#include "game/behaviortree/CEmmySearchingAction.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkEmmyChaseAction3_ovb0001;
struct UnkEmmyAI3_ovb0001;
struct UnkEmmy811;
void fn_71005480dc(UnkEmmy811* self, s32 phase);

// The AI's record of its chase.
struct UnkChaseState_l512e60 {
    u64 id;  // 0x0: all ones for none
    u8 pad_0x8[0x438 - 0x8];
    f32 distance;  // 0x438
};

// The AI component, as far as this function reads it.
struct UnkAI_l512e60 {
    virtual const base::reflection::CType* refl_GetDynamicClass();
    u8 pad_0x8[0x8];
    ReflectedObject* char_class;  // 0x10
    u8 pad_0x18[0x1260 - 0x18];
    CBlackboard blackboard;  // 0x1260
};

// The EMMY's AI component (CEmmyAIComponent).
struct UnkEmmyAI_l512e60 : UnkAI_l512e60 {
    u8 pad_0x1350[0x146c8 - 0x1350];
    UnkChaseState_l512e60 chase;  // 0x146c8

    // vtable slot 0x808: how long the E.M.M.I. may be off camera before the chase ends.
    f32 vf_0x808() {
        return reinterpret_cast<f32 (*)(UnkEmmyAI_l512e60*)>((*reinterpret_cast<void***>(this))[0x808 / 8])(this);
    }
};
static_assert(__builtin_offsetof(UnkEmmyAI_l512e60, blackboard) == 0x1260, "layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l512e60, chase) == 0x146c8, "layout");

bool fn_710054b390(char* p0, char* p1);

struct UnkChaseTargetInfo_l512e60 {
    u8 pad_0x0[0x7b9];
    bool field_0x7b9;
};

// The target actor, as far as this function reads it.
struct UnkChaseTarget_l512e60 {
    u8 pad_0x0[0x200];
    UnkChaseTargetInfo_l512e60* info;  // 0x200
};

struct UnkCentralState_l512e60 {
    u8 pad_0x0[0x10];
    s32 id;  // 0x10
};

struct UnkCentralUnit_l512e60 {
    u8 pad_0x0[0x40];
    UnkCentralState_l512e60* state;  // 0x40
};

struct UnkEmmyOwner_l512e60 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x240 - 0x228];
    UnkAI_l512e60* ai;  // 0x240

    UnkActor* Actor() { return reinterpret_cast<UnkActor*>(this); }
};

struct UnkEmmyChaseAction_l512e60 {
    u8 pad_0x0[0x18];
    UnkEmmyOwner_l512e60* owner;  // 0x18
    u8 pad_0x20[0x2c - 0x20];
    f32 field_0x2c;
    u8 pad_0x30[0x58 - 0x30];
    f32 field_0x58;
    f32 field_0x5c;
};

struct UnkEmmyChaseAction_7100513174;
struct UnkChaseAction_l5134a8;
bool fn_7100513174(UnkEmmyChaseAction_7100513174* self);
void fn_71005134a8(UnkChaseAction_l5134a8* self);

template <class T>
static inline void SetProperty(CBlackboard* blackboard, UnkPropertyName* name, T* value) {
    if (CBlackboard::CSection* section = fn_71010472e0(blackboard, g_unk_71726b7cb8)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<T>();
            v.value = value;
            fn_7100332c80(section, name, &v);
        }
    }
}

// The lazily created registry's central unit.
static inline UnkCentralUnit_l512e60* CentralUnit() {
    UnkDoorRegistry_b61* reg = g_unk_71726bee10;
    if (!reg) {
        reg = static_cast<UnkDoorRegistry_b61*>(AllocateObject(4, 0x3f));
        fn_7100ddb6dc(reg);
        g_unk_71726bee10 = reg;
    }
    return reinterpret_cast<UnkCentralUnit_l512e60*>(fn_7100ddb768(reinterpret_cast<UnkUnit2547*>(reg)));
}

// The AI and its character class component, both null without an AI.
struct UnkChaseParts_l512e60 {
    UnkEmmyAI_l512e60* ai;
    ReflectedObject* char_class;

    explicit UnkChaseParts_l512e60(UnkAI_l512e60* emmy) : ai(nullptr), char_class(nullptr) {
        if (!emmy)
            return;
        ai = static_cast<UnkEmmyAI_l512e60*>(emmy);
        ReflectedObject* object = emmy->char_class;
        if (object && fn_710009d50c(object->refl_GetDynamicClass(), fn_710051e010()))
            char_class = object;
    }
};

s32 fn_7100512e60(UnkEmmyChaseAction_l512e60* self, f32 dt) {
    // The AI component's blackboard is reached through the cast's own result.
    UnkAI_l512e60* emmy = self->owner->ai;
    if (emmy && !fn_710009d50c(emmy->refl_GetDynamicClass(), fn_710053b934()))
        emmy = nullptr;
    UnkChaseParts_l512e60 parts(emmy);
    UnkEmmyAI_l512e60* ai = parts.ai;
    ReflectedObject* char_class = parts.char_class;

    if (fn_7100d7bea0(self->owner->Actor(), 1)) {
        self->field_0x58 = 0.0f;
        self->field_0x5c += dt;
    } else {
        self->field_0x58 += dt;
    }
    fn_710051270c(reinterpret_cast<UnkEmmyChaseAction3_ovb0001*>(self), dt);

    if (ai->chase.id != ~0ull) {
        if (UnkAnimationComponent* animation = self->owner->animation) {
            if (!fn_710117ae38(animation, ai->chase.id, false))
                fn_7100546654(reinterpret_cast<UnkEmmyAI3_ovb0001*>(ai));
        }
    }

    UnkActor* target = fn_7100d7c990(self->owner->Actor());
    if (!char_class || !target)
        return 2;

    char* path = fn_710054abc4(reinterpret_cast<char*>(ai), target);
    bool in_view = fn_710054b390(reinterpret_cast<char*>(ai), path);
    bool timed_out = false;
    if (ai->chase.distance < 15000.0f)
        timed_out = self->field_0x58 >= ai->vf_0x808();

    if (!path || (fn_7100513174(reinterpret_cast<UnkEmmyChaseAction_7100513174*>(self)) && (timed_out || !in_view))) {
        fn_71005480dc(reinterpret_cast<UnkEmmy811*>(ai), 1);
    } else {
        UnkChaseTargetInfo_l512e60* info = reinterpret_cast<UnkChaseTarget_l512e60*>(target)->info;
        if (info && !info->field_0x7b9) {
            UnkCentralState_l512e60* state = CentralUnit()->state;
            if ((state && (state->id == 2 || state->id == 6)) || fn_710009d50c(ai->refl_GetDynamicClass(), fn_71004fa488()))
                fn_7100547428(reinterpret_cast<UnkEmmyActor_b55*>(ai), 2, target, in_view);
        }
    }

    if (!fn_710051327c(reinterpret_cast<UnkEmmyChaseAction3_ovb0001*>(self)) && ai->chase.id == ~0ull) {
        CBlackboard* blackboard = &emmy->blackboard;
        bool lost = true;
        SetProperty(blackboard, &g_unk_71726df1b8, &lost);
        fn_7100544a34(reinterpret_cast<UnkEmmyActor_b55*>(ai), g_unk_71726df1a0, true);
        return 5;
    }
    fn_71005134a8(reinterpret_cast<UnkChaseAction_l5134a8*>(self));
    self->field_0x2c += dt;
    return 2;
}
