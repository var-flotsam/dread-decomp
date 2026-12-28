// CElevatorUsableComponent unit (tools/tu_map.py unit 1591): ends the elevator's use. It runs the scenario's
// "CurrentScenario.ElevatorEndUse_<owner name>" script function, notifies the environment manager and
// switches the player's input off while the owner plays one of the class's two end animations (or the
// owner has the component fn_71004067a4 looks for), else on; then the plain use (fn_7100aa2570). On show it
// picks the loading screen kind (+0x550, when unset), tells the unit's listeners, stores true under the
// usable's property in the scenario's blackboard section and travels to the three names at +0x558..+0x568,
// as CTrainUsableComponent_Travel_la99e70.cpp does.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/UnkNamedRegistry.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CInputComponent.h"
#include "game/CScenario.h"
#include "game/CUsableComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2557.h"
#include "game/UnkTU57.h"
#include "game/UnkTUProperty.h"
#include "game/UnkTypedValue.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::reflection::ReflectedObject;

struct UnkClone_fn_710082d0ac;
using UnkElevatorListeners = base::DeferredSet<base::DeferredCallback<u64>>;
extern template void base::refl_DeferredInvoke<UnkClone_fn_710082d0ac, u64>(UnkElevatorListeners*, const u64*);

struct UnkLinkGroups;
struct UnkInputComponent;

extern u8 g_unk_7172750910[] __attribute__((visibility("hidden")));

struct UnkElevatorPlayer_la82124 {
    u8 pad_0x0[0x1d8];
    UnkInputComponent* input;  // 0x1d8
};

struct UnkElevatorClass_la82124 {
    u8 pad_0x0[0x1b8];
    CStrId ids[4];  // 0x1b8
};

struct UnkElevatorOwner_la82124 {
    u8 pad_0x0[0x30];
    CStrId name;  // 0x30
    u8 pad_0x38[0x1e8];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkElevatorValue_la82124 {
    UnkPropertyName name;
    u64 field_0x8;
};

struct UnkElevatorUsable_la82124 {
    u8 pad_0x0[0x10];
    ReflectedObject* object;  // 0x10
    void* field_0x18;
    u8 pad_0x20[0x10];
    UnkElevatorOwner_la82124* owner;  // 0x30
    u8 pad_0x38[0x498];
    UnkElevatorValue_la82124* values;  // 0x4d0
    u64* keys;  // 0x4d8
    u32 count;  // 0x4e0
    u8 pad_0x4e4[0x68];
    s32 eDirection;  // 0x54c
    u32 kind;        // 0x550
    CStrId sLevelName;  // 0x558
    CStrId sScenarioName;  // 0x560
    CStrId sTargetSpawnPoint;  // 0x568
    f32 field_0x570;
};

// The object at +0x10 as the elevator's class (not checked for null).
static inline UnkElevatorClass_la82124* ElevatorClass(UnkElevatorUsable_la82124* self) {
    ReflectedObject* object = self->object;
    return fn_710009d50c(object->refl_GetDynamicClass(), fn_7100a7f920())
               ? reinterpret_cast<UnkElevatorClass_la82124*>(object)
               : nullptr;
}

// Stores the bool at `value` under `name` in the blackboard section `section` names (unless the
// blackboard is locked).
static inline void SetSectionBool(CBlackboard* blackboard, const CStrId& section, UnkPropertyName* name, bool* value) {
    if (CBlackboard::CSection* s = fn_71010472e0(blackboard, section)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<bool>();
            v.value = value;
            fn_7100332c80(s, name, &v);
        }
    }
}

// The loading screen, created on first use.
static inline UnkLoadingScreen* LoadingScreen() {
    UnkLoadingScreen* screen = g_unk_7101d47380;
    if (!screen) {
        screen = static_cast<UnkLoadingScreen*>(AllocateObject(0x220, 0x3f));
        fn_7100e0f89c(screen);
        g_unk_7101d47380 = screen;
    }
    return screen;
}

// The environment manager, created on first use.
static inline void* EnvironmentManager() {
    void* manager = g_unk_7101d47368;
    if (!manager) {
        manager = AllocateObject(0x4c8, 0x3f);
        fn_7100d8ced8(manager);
        g_unk_7101d47368 = manager;
    }
    return manager;
}

// The id's whole string, counting the read.
static inline const CRntString& UseName(const CStrId& id) {
    ++id.data->reads;
    return id.data->String();
}

void fn_7100a82124(UnkElevatorUsable_la82124* self, bool show) {
    auto* player = reinterpret_cast<UnkElevatorPlayer_la82124*>(fn_7100dec788(g_unk_7101d47310));
    UnkInputComponent* input = player ? player->input : nullptr;
    void* component = fn_71004067a4(self->field_0x18);
    {
        CRntString call = CRntString_ConcatCStringFirst("CurrentScenario.ElevatorEndUse_", &UseName(self->owner->name));
        fn_7100000790(call.data, g_empty_text);
    }
    UnkAnimationComponent* animation = self->owner->animation;
    u64 end_a = ElevatorClass(self)->ids[3].data->Key();
    u64 end_b = ElevatorClass(self)->ids[2].data->Key();
    if (fn_710117ae38(animation, end_a, false) || fn_710117ae38(animation, end_b, false) || component) {
        fn_7100d8e0a0(EnvironmentManager());
        if (input)
            fn_7100872460(input, false, false, g_unk_7172750910);
    } else if (input) {
        fn_7100872460(input, true, false, g_unk_7172750910);
    }
    fn_7100aa2570(reinterpret_cast<UnkUsableDialog_A6_b62*>(self), show);
    if (!show)
        return;
    if (self->kind == 0)
        self->kind = self->eDirection != 0 ? 3 : 2;
    {
        u64 arg = reinterpret_cast<u64>(self);
        base::refl_DeferredInvoke<UnkClone_fn_710082d0ac, u64>(
            reinterpret_cast<UnkElevatorListeners*>(&g_unk_7172753260), &arg);
    }
    UnkGameManager* manager = g_unk_7101d47310;
    CBlackboard* blackboard = &manager->field_0x968;
    CStrId section_id = fn_71011a2fbc(manager->field_0x608);
    {
        u64 index = 0;
        u32 count = self->count;
        if (count) {
            u64* keys = self->keys;
            u64 key = (u64)reinterpret_cast<UnkProperty*>(g_unk_7172753148)->name.data;
            for (; index != count; ++index) {
                if (keys[index] == key)
                    break;
            }
        }
        UnkElevatorValue_la82124* values = self->values;
        bool used = true;
        SetSectionBool(blackboard, section_id, &values[index].name, &used);
    }
    fn_7100e10d78(LoadingScreen(), self->kind);
    UnkGameManager* gm = g_unk_7101d47310;
    const CRntString& a = UseName(self->sLevelName);
    const CRntString& b = UseName(self->sScenarioName);
    const CRntString& c = UseName(self->sTargetSpawnPoint);
    fn_7100df28d0(gm, a, b, c, CStrId(g_empty_text, true), true, CRntString(g_empty_text),
                  base::global::CStrId::Empty(), 0, nullptr, self->field_0x570);
}
