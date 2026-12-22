// Unit 2702 (CAIComponent's neighbourhood): adds a string id to (or removes it from) an AI's small list
// of reasons to be ignored, recomputes the ignored flag (track, timed override, listed reasons) and
// notifies the AI when it changed. Names and layouts are placeholders.
#include <algorithm>
#include <new>

#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CCharClassEventScenarioComponent.h"
#include "game/UnkAnimationComponent.h"
#include "reflected/CCharClassIgnoreAITrack.h"
#include "types.h"

using base::global::CStrId;

// As src/game/CCharClassEventScenarioComponent/CCharClassEventScenarioComponent_Scenario_ovb0097.cpp
// defines them.
struct __attribute__((packed)) UnkScenarioIdList_ovb0097 {
    u32 count;
    CStrId ids[4];  // 0x4
};
static_assert(sizeof(UnkScenarioIdList_ovb0097) == 0x24, "UnkScenarioIdList_ovb0097 layout");

struct UnkIgnoreOwner_l0ff850 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;
};

struct UnkIgnoreAI_l0ff850;
struct UnkIgnoreAIVtbl_l0ff850 {
    void* pad_0x0[230];
    void (*vf_0x730)(UnkIgnoreAI_l0ff850* self);
};

// The ignored flag and what feeds it.
struct UnkIgnoreState_l0ff850 {
    bool ignored;  // 0x0
    u8 pad_0x1[2];
    UnkScenarioIdList_ovb0097 reasons;  // 0x3
    bool forced;                        // 0x27
};

struct UnkIgnoreAI_l0ff850 {
    UnkIgnoreAIVtbl_l0ff850* vtable;
    u8 pad_0x8[0x28];
    UnkIgnoreOwner_l0ff850* owner;  // 0x30
    u8 pad_0x38[0x11e9];
    UnkIgnoreState_l0ff850 state;  // 0x1221
    u8 pad_0x1249[3];
    f32 forced_time;  // 0x124c
};
static_assert(__builtin_offsetof(UnkIgnoreAI_l0ff850, forced_time) == 0x124c, "layout");

void fn_71010ff850(void* target, bool flag, void* arg) {
    auto* self = static_cast<UnkIgnoreAI_l0ff850*>(target);
    const CStrId& reason = *static_cast<const CStrId*>(arg);
    UnkIgnoreState_l0ff850& state = self->state;
    UnkScenarioIdList_ovb0097& list = state.reasons;

    CStrId* end = list.ids + list.count;
    CStrId* it = std::find_if(list.ids + 0, end, [&reason](const CStrId& id) { return id == reason; });
    if (flag) {
        if (it == end) {
            new (end) CStrId(reason);
            ++list.count;
        }
    } else if (it != end) {
        CStrId* last = end - 1;
        if (last != it)
            it->ReleaseAndTake(*last);
        fn_71007e572c(&list, list.count - 1);
    }

    const bool was_ignored = state.ignored;
    state.ignored = false;
    UnkAnimationComponent* animation = self->owner->animation;
    state.ignored = animation && fn_710117b348(animation, CCharClassIgnoreAITrack::refl_GetClass());
    if (state.forced) {
        state.ignored = true;
        if (self->forced_time <= 0.0f) {
            state.ignored = false;
            state.forced = false;
        }
    }
    if (list.count != 0)
        state.ignored = true;
    if (was_ignored != state.ignored)
        self->vtable->vf_0x730(self);
}
