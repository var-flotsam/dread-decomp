// CCharClassEventScenarioComponent unit (tools/tu_map.py unit 1251): counts down each pending action's timer
// and, when one runs out, sends its action to the animation of the linked actor and records its value.
// Names and layouts are placeholders.
#include "../../game_s2/UnkSpitSend.h"
#include "base/CountedRef.h"
#include "base/global/CRntVector.h"
#include "game/AnimTime.h"
#include "game/CCharClassEventScenarioComponent.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU341.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

// What a link's counted reference points at: the linked object at +0x10.
struct UnkScenarioLinkRef_l7e35fc {
    u8 pad_0x0[0x10];
    void* object;  // 0x10
};

// One link: a reflected property naming the actor, fetched into the counted reference on first use.
struct UnkScenarioLink_l7e35fc {
    u8 pad_0x0[0x8];
    u8 property[0x28];                   // 0x8
    u32 state;                           // 0x30
    u8 pad_0x34[0x4];
    UnkScenarioLinkRef_l7e35fc* target;  // 0x38, a base::CountedRef

    UnkScenarioLinkRef_l7e35fc* Target() {
        if (state == 1) {
            {
                UnkRefPtr ref = fn_710023b580(property);
                fn_7100234f78(reinterpret_cast<base::CountedRef*>(&target),
                              reinterpret_cast<const base::CountedRef*>(&ref));
            }
            state = 2;
        }
        return target;
    }
};

// A pending action: its id, the time left (negative when idle), where it starts and the value it records.
struct UnkScenarioAction_l7e35fc {
    u64 action;   // 0x0
    f32 timer;    // 0x8
    f32 start;    // 0xc
    u32 value;    // 0x10
    bool looped;  // 0x14
};

struct UnkScenarioTimer_ovb0097;

struct UnkScenarioTimers_l7e35fc {
    u8 pad_0x0[0x108];
    base::global::CRntVector<void*> links;  // 0x108
    u8 pad_0x130[0x180 - 0x130];
    base::global::CRntVector<UnkScenarioTimer_ovb0097> actions;  // 0x180
    base::global::CRntVector<u32> values;                        // 0x1a8
};
static_assert(__builtin_offsetof(UnkScenarioTimers_l7e35fc, links) == 0x108, "layout");
static_assert(__builtin_offsetof(UnkScenarioTimers_l7e35fc, actions) == 0x180, "layout");
static_assert(__builtin_offsetof(UnkScenarioTimers_l7e35fc, values) == 0x1a8, "layout");

UnkScenarioTimer_ovb0097& fn_71007e45dc(base::global::CRntVector<UnkScenarioTimer_ovb0097>* self, u32 index);
u32* fn_71007e47d4(void* values, u32 index);

struct UnkEventScenario_l7e2a88;

void fn_71007e35fc(UnkEventScenario_l7e2a88* scenario, f32 dt) {
    UnkScenarioTimers_l7e35fc* self = reinterpret_cast<UnkScenarioTimers_l7e35fc*>(scenario);
    base::global::CRntVector<void*>& links = self->links;
    for (u32 i = 0; i < links.count; i++) {
        UnkScenarioAction_l7e35fc* action =
            reinterpret_cast<UnkScenarioAction_l7e35fc*>(&fn_71007e45dc(&self->actions, i));
        if (!(action->timer >= 0.0f))
            continue;
        f32 left = action->timer - dt;
        action->timer = left;
        if (!(left < 0.0f))
            continue;
        action->timer = -1.0f;

        UnkScenarioLink_l7e35fc* link = reinterpret_cast<UnkScenarioLink_l7e35fc*>(
            fn_7100247340(reinterpret_cast<UnkCaterzillaLinks_ovb0054*>(&links), i));
        UnkScenarioLinkRef_l7e35fc* target = link->Target();
        if (!target || !target->object)
            continue;
        UnkWeakTarget* animation = fn_71007e4924(target->object);
        if (!animation)
            continue;

        base::reflection::UnkReflTypeIdArg mode;
        u64 id = action->action;
        mode.id = action->looped ? 2 : 0;
        f32 from = action->start;
        AnimTimeRef start = {kAnimTimeAbsolute, kAnimTimeFrames, from};
        base::reflection::UnkReflTypeIdArg mask;
        mask.id = base::global::timeline::AllLayers().bits;
        CAnimationComponent_SendActionToTrack(animation, id, 0xf4061ff25a2163d6, &mode, &g_action_blend_time_default, &start,
                                              &mask);
        u32 value = action->value;
        *fn_71007e47d4(&self->values, i) = value;
    }
}
