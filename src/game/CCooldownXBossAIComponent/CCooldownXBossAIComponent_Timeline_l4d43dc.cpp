// CCooldownXBossAIComponent unit: when the owner's part (+0x278) points back at this component and the link
// names an object, either switches that object's state on and sets one of its timeline entries, or sets one
// on the given actor's timeline.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/CountedRef.h"
#include "base/UnkDestructors.h"
#include "game/CCooldownXBossAIComponent.h"
#include "game/CCooldownXBossWindTunnelAttack.h"
#include "game/UnkTU341.h"
#include "game/UnkTU437.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkTimelineComponent.h"
#include "types.h"

extern const u64 g_unk_7101649b90;  // reached through the GOT
extern const u64 g_unk_7101649b88;  // reached through the GOT

// The object the link names, as far as this function reads it.
struct UnkCooldownLinked_l4d43dc {
    u8 pad_0x0[0x1b4];
    bool field_0x1b4;  // 0x1b4
    u8 pad_0x1b5[0x2e8 - 0x1b5];
    UnkTimelineComponent* timeline;  // 0x2e8
};

struct UnkCooldownCounted_l4d43dc : base::RefCounted {
    UnkCooldownLinked_l4d43dc* target;  // 0x10
};

// A link resolved from the source on first use (state 1 -> 2).
struct UnkCooldownLazyLink_l4d43dc {
    u8 pad_0x0[0x8];
    u8 source[0x28];  // 0x8
    u32 state;        // 0x30
    u8 pad_0x34[4];
    base::CountedRef handle;  // 0x38

    UnkCooldownCounted_l4d43dc* Resolve() {
        if (state == 1) {
            {
                base::UnkRefPtrMember fresh = fn_7100353be8(source);
                fn_710031d208(&handle, reinterpret_cast<const base::CountedRef*>(&fresh));
            }
            state = 2;
        }
        return static_cast<UnkCooldownCounted_l4d43dc*>(handle.ptr);
    }
    UnkCooldownLinked_l4d43dc* Target() {
        UnkCooldownCounted_l4d43dc* counted = Resolve();
        return counted ? counted->target : nullptr;
    }
};

struct UnkCooldownActor_l4d43dc {
    u8 pad_0x0[0x2e8];
    UnkTimelineComponent* timeline;  // 0x2e8
};

struct UnkCooldownActorState_l4d43dc {
    u8 pad_0x0[0x5e5];
    bool field_0x5e5;  // 0x5e5
};

struct UnkCooldownPart_l4d43dc {
    u8 pad_0x0[0x1a0];
    void* component;  // 0x1a0
};

struct UnkCooldownOwner_l4d43dc {
    u8 pad_0x0[0x278];
    UnkCooldownPart_l4d43dc* part;  // 0x278
};

struct UnkCooldownXBossAI_l4d43dc {
    u8 pad_0x0[0x30];
    UnkCooldownOwner_l4d43dc* owner;  // 0x30
    u8 pad_0x38[0x15510 - 0x38];
    u8 field_0x15510[0x15690 - 0x15510];
    UnkCooldownLazyLink_l4d43dc link;  // 0x15690
};
static_assert(__builtin_offsetof(UnkCooldownXBossAI_l4d43dc, link) == 0x15690, "");

static inline void SetIfKnown(UnkTimelineComponent* timeline, const u64* id) {
    if (timeline && fn_7100a2c13c(timeline, id)) {
        base::reflection::UnkReflTypeIdArg all;
        all.id = base::global::timeline::AllLayers().bits;
        fn_7100a2cb7c(timeline, id, &all.id, false, -1.0f);
    }
}

void fn_71004d43dc(UnkCooldownXBossAI_l4d43dc* self, UnkCooldownActor_l4d43dc* actor) {
    UnkCooldownOwner_l4d43dc* owner = self->owner;
    if (!owner || !owner->part || owner->part->component != self->field_0x15510)
        return;
    if (!self->link.Target())
        return;
    UnkCooldownActorState_l4d43dc* state = fn_71004cc860(actor);
    if (state && state->field_0x5e5 && !self->link.Resolve()->target->field_0x1b4) {
        fn_7100232864(reinterpret_cast<UnkEntityState*>(self->link.Target()), true);
        SetIfKnown(self->link.Resolve()->target->timeline, &g_unk_7101649b88);
    } else {
        SetIfKnown(actor->timeline, &g_unk_7101649b90);
    }
}
