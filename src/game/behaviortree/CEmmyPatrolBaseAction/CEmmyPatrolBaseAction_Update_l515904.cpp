// behaviortree::CEmmyPatrolBaseAction's unit (tools/tu_map.py unit 803): the action's update. Counts down
// the timer at +0x118 (setting +0x11c when it runs out), restarts the patrol (or stops the navigation
// with a kind-5 block when that fails), lets the owner's CEmmyAIComponent react to the actor it has to act
// against, then, in AI state 2 or 1, enters the matching state and writes it to the blackboard section
// g_unk_71726b7cb8. Always returns 2 (running).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/UnkAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkTU811.h"
#include "game/UnkTypedValue.h"
#include "game/behaviortree/CBehavior.h"
#include "game/behaviortree/CEmmyChaseAction.h"
#include "game/behaviortree/CEmmyPatrolAction.h"
#include "game/behaviortree/CEmmyPatrolBaseAction.h"
#include "game/behaviortree/CEmmySearchingAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::global::CStrId;

struct UnkEmmyActor_b55;

// The point the AI component is told to go to (fn_7100552d78).
struct UnkEmmyGoal_l515904 {
    u32 field_0x0;
    u32 field_0x4;
    u32 field_0x8;
};

// What the AI component is doing about its target.
struct UnkEmmyChaseState_l515904 {
    s32 state;  // 0x0
    u8 pad_0x4[0x4];
    u32 goal_x;  // 0x8
    u32 goal_y;  // 0xc
};

// The AI component every enemy has (CAIComponent).
struct UnkAI_l515904 : base::reflection::ReflectedObject {
    u64 pad_0x8[(0x4a0 - 0x8) / 8];
    u32 pad_0x4a0[2];
    u64 pad_0x4a8[(0x1260 - 0x4a8) / 8];
    CBlackboard blackboard;  // 0x1260
    u64 pad_0x1350[(0x146b0 - 0x1350) / 8];
};
static_assert(sizeof(UnkAI_l515904) == 0x146b0, "UnkAI_l515904 layout");

// The E.M.M.I.'s (CEmmyAIComponent).
struct UnkEmmyAI_l515904 : UnkAI_l515904 {
    u8 pad_0x146b0[0x14b48 - 0x146b0];
    UnkEmmyChaseState_l515904 chase;  // 0x14b48
    u8 pad_0x14b58[0x29eec - 0x14b58];
    u32 field_0x29eec;
    u8 pad_0x29ef0[0x35];
    bool field_0x29f25;
    u8 pad_0x29f26[0x2a250 - 0x29f26];
    u32 field_0x2a250;

    bool vf_0x7d8() {
        return reinterpret_cast<bool (*)(UnkEmmyAI_l515904*)>((*reinterpret_cast<void***>(this))[0x7d8 / 8])(this);
    }
};
static_assert(__builtin_offsetof(UnkEmmyAI_l515904, chase) == 0x14b48, "UnkEmmyAI_l515904 layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l515904, field_0x2a250) == 0x2a250, "UnkEmmyAI_l515904 layout");

struct UnkPatrolOwner_l515904 {
    u8 pad_0x0[0x240];
    UnkAI_l515904* ai;
};

// An entry of the action's patrol list (fn_7100515ffc).
struct UnkPatrolEntry_l515904 {
    u8 pad_0x0[0x8];
    u32 field_0x8;
    u32 field_0xc;
};

// The route handed to the AI component's search.
struct UnkPatrolRoute_l515904 {
    u8 pad_0x0[0x18];
    u8 entries[0x10];  // 0x18
};

struct UnkPatrolUpdate_l515904 {
    void** vtable;
    u8 pad_0x8[0x10];
    UnkPatrolOwner_l515904* owner;  // 0x18
    u8 pad_0x20[0xf0];
    u32 field_0x110;
    u32 field_0x114;
    f32 timer;  // 0x118
    bool field_0x11c;
    u8 pad_0x11d[0x3];
    UnkPatrolRoute_l515904 route;  // 0x120

    // vtable slot 0xc8: how far the action senses its target.
    f32 vf_0xc8() { return reinterpret_cast<f32 (*)(UnkPatrolUpdate_l515904*)>(vtable[0xc8 / 8])(this); }
};

struct UnkPatrolBase_ovb0118;

// A callback bound to the action: the object and the function called with it.
struct UnkPatrolCallback_l515904 {
    UnkPatrolBase_ovb0118* self;
    void (*fn)(UnkPatrolBase_ovb0118*);
};

void* fn_7100515ffc(void* points, u32 index);
struct UnkSelf_54b2b0;
bool fn_710054b120(UnkSelf_54b2b0* self, void* a1);
bool fn_710054b200(UnkEmmyAI_l515904* ai, const base::math::CVector2D* position);
void fn_71005472d0(UnkEmmyAI_l515904* ai);
struct UnkEmmyAI_l54a798;
bool fn_710054a798(UnkEmmyAI_l54a798* self, f32 radius);
void fn_7100552d78(UnkEmmyAI_l515904* ai, const UnkEmmyGoal_l515904* goal);

// The parameter blocks' options: a value and whether it was given.
template <class T>
struct UnkOption_l515904 {
    T value;
    bool set;

    UnkOption_l515904() : set(false) {}
    void Set(T v) {
        value = v;
        set = true;
    }
};

struct UnkOptionVec_l515904 {
    f32 x;
    f32 y;
    f32 z;

    UnkOptionVec_l515904() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct UnkOptionCallback_l515904 {
    void* context;
    void (*fn)();

    UnkOptionCallback_l515904() : context(nullptr), fn(nullptr) {}
};

// What every kind of block has.
struct UnkParamsBase_l515904 {
    void** vtable;
    UnkOption_l515904<UnkOptionVec_l515904> direction;  // 0x8
    UnkOption_l515904<f32> field_0x18;
    UnkOptionCallback_l515904 on_end;  // 0x20
    bool has_on_end;                   // 0x30
    u32 kind;

    explicit UnkParamsBase_l515904(void** vtable_) : has_on_end(false) { vtable = vtable_; }
};

// The block that stops the navigation.
struct UnkStopParams_l515904 : UnkParamsBase_l515904 {
    UnkOption_l515904<bool> field_0x38;
    UnkOption_l515904<bool> field_0x3a;
    UnkOption_l515904<bool> field_0x3c;

    UnkStopParams_l515904() : UnkParamsBase_l515904(g_unk_7101a25b10 + 2) {
        kind = 5;
        field_0x18.Set(0.0f);
    }
};

static inline UnkEmmyAI_l515904* EmmyAI(UnkPatrolUpdate_l515904* self) {
    UnkAI_l515904* ai = self->owner->ai;
    if (ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_710053b934()))
        return static_cast<UnkEmmyAI_l515904*>(ai);
    return nullptr;
}

static inline void EnterState(UnkEmmyAI_l515904* ai, char* state) {
    fn_7100544a34(reinterpret_cast<UnkEmmyActor_b55*>(ai), state, true);
}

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

// Sends the AI to where it last had its target and starts the search there.
static inline void StartSearch(UnkEmmyAI_l515904* ai) {
    {
        UnkEmmyGoal_l515904 goal = {ai->chase.goal_x, ai->chase.goal_y, 0};
        fn_7100552d78(ai, &goal);
    }
    EnterState(ai, g_unk_71726df1a0);
    bool searching = true;
    SetProperty(&ai->blackboard, &g_unk_71726df1a8, &searching);
    if (ai->field_0x29eec == 0)
        ai->field_0x2a250 = 0;
}

static inline void StartChase(UnkEmmyAI_l515904* ai) {
    EnterState(ai, g_unk_71726debd0);
    SetProperty(&ai->blackboard, &g_unk_71726debd8, reinterpret_cast<CStrId*>(g_unk_71726ded60));
}

s32 fn_7100515904(UnkPatrolUpdate_l515904* self, f32 dt) {
    UnkEmmyAI_l515904* ai = EmmyAI(self);
    if (!ai)
        return 2;
    void* navigation = fn_71010fccf8(reinterpret_cast<UnkAIComponent*>(ai));
    if (self->timer != 0.0f) {
        f32 left = self->timer - dt;
        self->timer = left;
        if (left <= 0.0f) {
            self->timer = 0.0f;
            self->field_0x11c = true;
        }
    }
    if (navigation) {
        bool started = false;
        if (self->field_0x11c) {
            if (UnkEmmyAI_l515904* emmy = EmmyAI(self)) {
                UnkPatrolRoute_l515904* route = &self->route;
                auto* entry = static_cast<UnkPatrolEntry_l515904*>(fn_7100515ffc(route->entries, 0));
                entry->field_0x8 = self->field_0x110;
                entry->field_0xc = self->field_0x114;
                auto* base = reinterpret_cast<UnkPatrolBase_ovb0118*>(self);
                UnkPatrolCallback_l515904 a = {base, fn_7100516468};
                UnkPatrolCallback_l515904 b = {base, fn_7100516474};
                UnkPatrolCallback_l515904 none = {nullptr, nullptr};
                started = fn_7100556c00(reinterpret_cast<UnkEmmyAI_b0068*>(emmy), true,
                                        reinterpret_cast<const UnkEmmySearchCallback_b0068*>(&a),
                                        reinterpret_cast<const UnkEmmySearchCallback_b0068*>(&b), 1, route,
                                        reinterpret_cast<const UnkEmmySearchCallback_b0068&>(none));
            }
        } else {
            started = fn_710051564c(reinterpret_cast<UnkPatrolBase_b55*>(self), false);
        }
        if (!started) {
            UnkStopParams_l515904 params;
            fn_71006f4b0c(navigation, &params, 0);
        }
    }
    if (UnkActor* target = fn_7100d7c990(reinterpret_cast<UnkActor*>(self->owner))) {
        if (void* found = fn_710054abc4(reinterpret_cast<char*>(ai), target)) {
            if (fn_710054b120(reinterpret_cast<UnkSelf_54b2b0*>(ai), found)) {
                f32 x = target->field_0x44;
                f32 y = target->field_0x54;
                f32 z = target->field_0x64;
                base::math::CVector3D position = {x, y, z};
                base::math::CVector2D flat;
                fn_710007b430(&flat, &position);
                fn_7100547428(reinterpret_cast<UnkEmmyActor_b55*>(ai), fn_710054b200(ai, &flat) ? 2 : 1, target,
                              false);
                fn_71005472d0(ai);
            } else if (fn_710054a798(reinterpret_cast<UnkEmmyAI_l54a798*>(ai), self->vf_0xc8())) {
                fn_7100547428(reinterpret_cast<UnkEmmyActor_b55*>(ai), 1, target, false);
            }
        }
    }
    switch (ai->chase.state) {
    case 1:
        StartSearch(ai);
        break;
    case 2:
        if (!ai->field_0x29f25 && !ai->vf_0x7d8())
            StartChase(ai);
        else
            StartSearch(ai);
        break;
    }
    return 2;
}
