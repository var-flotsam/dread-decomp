// CQuetzoaAIComponent's unit (tools/tu_map.py, unit 973): after the base's step (fn_71003acb5c), keeps weak
// handles (+0x14ac0, +0x14ac8) to what fn_7100382150 finds for the actors of two lazily resolved links, then
// sets g_unk_710164a3c8 on the owner's timeline (+0x2e8) to the mask of all timeline layers.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/CountedRef.h"
#include "game/CBossAIComponent.h"
#include "game/CGameLink.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkTimelineComponent.h"
#include "game/behaviortree/CGoToWallFronPathAction.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct CActor;
struct UnkActor;
struct UnkMagnetPathHolder_b52;

struct UnkQuetzoaTimelineKey_l64a364;
extern UnkQuetzoaTimelineKey_l64a364 g_unk_710164a3c8;  // reached through the GOT

// The actor of a link resolved from its path on first use.
static inline UnkActor* Actor(CGameLink<CActor>& link) {
    if (link.state == 1) {
        {
            UnkRefPtr fresh = fn_710023b580(&link.path);
            fn_7100234f78(&link.handle, reinterpret_cast<const base::CountedRef*>(&fresh));
        }
        link.state = 2;
    }
    return reinterpret_cast<UnkActor*>(link.Target());
}

struct UnkQuetzoaOwner_l64a364 {
    u8 pad_0x0[0x2e8];
    UnkTimelineComponent* timeline;  // 0x2e8
};

struct UnkQuetzoaAI_l64a364 {
    u8 pad_0x0[0x30];
    UnkQuetzoaOwner_l64a364* owner;  // 0x30
    u8 pad_0x38[0x14a30 - 0x38];
    CGameLink<CActor> first_link;   // 0x14a30
    u8 pad_0x14a70[0x8];
    CGameLink<CActor> second_link;  // 0x14a78
    u8 pad_0x14ab8[0x8];
    WeakHandle* first;   // 0x14ac0
    WeakHandle* second;  // 0x14ac8
};
static_assert(__builtin_offsetof(UnkQuetzoaAI_l64a364, second) == 0x14ac8, "layout");

void fn_710064a364(UnkQuetzoaAI_l64a364* self) {
    fn_71003acb5c(reinterpret_cast<UnkCoreXAI_A2_b73*>(self));
    if (Actor(self->first_link) && fn_7100382150(Actor(self->first_link))) {
        auto* found = reinterpret_cast<UnkWeakTarget*>(fn_7100382150(Actor(self->first_link)));
        AssignRef(&self->first, GetWeakHandle(found));
    }
    if (Actor(self->second_link) && fn_7100382150(Actor(self->second_link))) {
        auto* found = reinterpret_cast<UnkWeakTarget*>(fn_7100382150(Actor(self->second_link)));
        AssignRef(&self->second, GetWeakHandle(found));
    }
    if (UnkTimelineComponent* timeline = self->owner->timeline) {
        base::reflection::UnkReflTypeIdArg mask;
        mask.id = base::global::timeline::AllLayers().bits;
        fn_7100a2cb7c(timeline, reinterpret_cast<const u64*>(&g_unk_710164a3c8), &mask.id, false, -1.0f);
    }
}
