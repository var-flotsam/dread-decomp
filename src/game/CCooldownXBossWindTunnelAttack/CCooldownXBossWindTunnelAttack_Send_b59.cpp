// CCooldownXBossWindTunnelAttack's unit (tools/tu_map.py): when the owner's (+0x8) timeline (+0x2e8) has an
// entry for a fixed id (g_unk_7101649b38), sets it to the mask of all timeline layers; then looks up the
// entity named by the string id g_unk_71726d8110 (fn_7100debbc8 of the game manager, with the flags
// g_unk_71727bebb8) and sends its character class (+0x220) a request (descriptors as UnkSpitSend).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CCooldownXBossWindTunnelAttack.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkTimelineComponent.h"
#include "../../game_s2/UnkSpitSend.h"
#include "types.h"

struct UnkWeakTarget;
extern const u64 g_unk_7101649b38;  // reached through the GOT

struct UnkWindTunnelOwner_b59 {
    u8 pad_0x0[0x2e8];
    UnkTimelineComponent* field_0x2e8;
};

struct UnkWindTunnel_b59 {
    u8 pad_0x0[0x8];
    UnkWindTunnelOwner_b59* owner;
};

// The pooled string an id points at: its text is at +0x10, and the text's key (the CRC-64) is the
// 64-bit id the game manager looks entities up by.
struct UnkStringDataText_b59 {
    u8 pad_0x0[0x10];
    base::global::CRntString field_0x10;  // 0x10
};

// The entity the lookup gives, as far as this function reads it: the object at +0x220 it sends the request to.
struct UnkWindTunnelEntity_b59 {
    u8 pad_0x0[0x220];
    void* field_0x220;  // 0x220
};

void fn_71004cc644(UnkWindTunnel_b59* self) {
    if (UnkTimelineComponent* timeline = self->owner->field_0x2e8) {
        if (fn_7100a2c13c(timeline, &g_unk_7101649b38)) {
            base::reflection::UnkReflTypeIdArg all;
            all.id = base::global::timeline::AllLayers().bits;
            fn_7100a2cb7c(timeline, &g_unk_7101649b38, &all.id, false, -1.0f);
        }
    }
    UnkGameManager* manager = g_unk_7101d47310;
    u64 key;
    alignas(8) u32 flags;
    u32 flags_value = g_unk_71727bebb8;
    const base::global::CRntString& name =
        reinterpret_cast<const UnkStringDataText_b59*>(g_unk_71726d8110.data)->field_0x10;
    key = name.key;
    flags = flags_value;
    UnkWeakTarget* entity = fn_7100debbc8(manager, &key, &flags);
    if (!entity)
        return;
    void* anim = reinterpret_cast<UnkWindTunnelEntity_b59*>(entity)->field_0x220;
    if (!anim)
        return;
    base::reflection::UnkReflTypeIdArg mode;
    mode.id = 0;
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(anim, 0x17b48319c6b12217, 0xf4061ff25a2163d6, &mode, &g_action_blend_time_default, &g_anim_time_ref_start, &mask);
}
