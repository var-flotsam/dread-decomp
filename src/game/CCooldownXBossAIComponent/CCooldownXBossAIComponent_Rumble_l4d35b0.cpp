// CCooldownXBossAIComponent unit: when the linked object's target (+0x200) is `target` and `skip` is clear,
// stops the rumbles, unregisters the component and tells the entity named by g_unk_71726d8748 to play its
// action and reset its timeline entry.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/CountedRef.h"
#include "base/UnkDestructors.h"
#include "base/global/CStrId.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2730.h"
#include "game/UnkTU341.h"
#include "game/UnkTU437.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkTimelineComponent.h"
#include "types.h"

using base::global::CStrId;

extern CStrId g_unk_71726d8748 __attribute__((visibility("hidden")));
extern const u64 g_unk_7101649b60;  // reached through the GOT

struct UnkCooldownCounted_l4d35b0 : base::RefCounted {
    void* target;  // 0x10
};

// A link resolved from the source on first use (state 1 -> 2); state 0 is no link.
struct UnkCooldownLazyLink_l4d35b0 {
    u8 pad_0x0[0x8];
    u8 source[0x28];  // 0x8
    u32 state;        // 0x30
    u8 pad_0x34[4];
    base::CountedRef handle;  // 0x38

    void Resolve() {
        if (state == 1) {
            {
                base::UnkRefPtrMember fresh = fn_7100353be8(source);
                fn_710031d208(&handle, reinterpret_cast<const base::CountedRef*>(&fresh));
            }
            state = 2;
        }
    }
};

struct UnkCooldownLinked_l4d35b0 {
    u8 pad_0x0[0x200];
    void* target;  // 0x200
};

struct UnkCooldownEntity_l4d35b0 {
    u8 pad_0x0[0x220];
    void* animation;  // 0x220
    u8 pad_0x228[0xc0];
    UnkTimelineComponent* timeline;  // 0x2e8
};

struct UnkCooldownXBossAI_l4d35b0 {
    u8 pad_0x0[0x30];
    void* owner;  // 0x30
    u8 pad_0x38[0x15790 - 0x38];
    UnkCooldownLazyLink_l4d35b0 link;  // 0x15790

    void* LinkedTarget() {
        if (link.state == 0)
            return nullptr;
        link.Resolve();
        UnkCooldownCounted_l4d35b0* counted = static_cast<UnkCooldownCounted_l4d35b0*>(link.handle.ptr);
        auto* linked = static_cast<UnkCooldownLinked_l4d35b0*>(fn_71004067a4(counted ? counted->target : nullptr));
        return linked ? linked->target : nullptr;
    }
};
static_assert(__builtin_offsetof(UnkCooldownXBossAI_l4d35b0, link) == 0x15790, "");

// CLEANUP(steering): offset-form: the second rumble's name is reached from the entity's name beside it
void fn_71004d35b0(UnkCooldownXBossAI_l4d35b0* self, void* target, u32 skip) {
    void* linked = self->LinkedTarget();
    if (skip != 0 || linked != target)
        return;
    fn_7100232c68(self->owner);
    static const CStrId s_laser("COOLDOWNX_LASERRUMBLE", true);
    fn_7100e03a78(g_unk_7101d47310, const_cast<CStrId*>(&s_laser));
    static const CStrId s_wind("COOLDOWNX_WINDTUNNELWINDRUMBLE", true);
    (void)s_wind;
    // This is s_wind, 0x20 bytes after the entity's name in the unit's statics; the original reaches it from there.
    fn_7100e03a78(g_unk_7101d47310, &g_unk_71726d8748 + 4);
    fn_7101199818(g_unk_7101d47330, self);

    UnkGameManager* manager = g_unk_7101d47310;
    alignas(8) u32 flags;
    base::reflection::UnkReflTypeIdArg all;
    base::reflection::UnkReflTypeIdArg mode;
    base::reflection::UnkReflTypeIdArg mask;
    u32 flags_value = g_unk_71727bebb8;
    UnkCooldownEntity_l4d35b0* entity;
    {
        u64 key = g_unk_71726d8748.data->Key();
        flags = flags_value;
        entity = reinterpret_cast<UnkCooldownEntity_l4d35b0*>(fn_7100debbc8(manager, &key, &flags));
    }
    if (!entity)
        return;
    if (void* animation = entity->animation) {
        mode.id = 0;
        mask.id = base::global::timeline::AllLayers().bits;
        CAnimationComponent_SendActionToTrack(animation, 0x3d73722bcf353a54, 0xf4061ff25a2163d6, &mode,
                                              &g_action_blend_time_default, &g_anim_time_ref_start, &mask);
    }
    if (UnkTimelineComponent* timeline = entity->timeline) {
        all.id = base::global::timeline::AllLayers().bits;
        fn_7100a2cb7c(timeline, &g_unk_7101649b60, &all.id, false, -1.0f);
    }
}
