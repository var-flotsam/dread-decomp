// CBossAIComponent's unit (tools/tu_map.py): when the subject allows it and the AI agrees, sends the current
// action to the owner's animation with a blend time, and remembers the index when it is refused.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/timeline/TLayers.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/AnimTime.h"
#include "game/CBossAIComponent.h"
#include "game/UnkTU1730.h"
#include "types.h"

struct UnkSubject {
    u8 pad_0x0[0x50c];
    u8 field_0x50c;
    u8 pad_0x50d;
    u8 field_0x50e;
};

struct UnkSelf_71003ad45c {
    u8 pad_0x0[0x1140];
    s32 field_0x1140;
    u8 pad_0x1144[0x136c0];
    s32 field_0x14804;
    u8 pad_0x14808[0x100];
    UnkSubject* field_0x14908;
};

struct UnkBossOwner_l3ad4dc {
    u8 pad_0x0[0x220];
    void* animation;
};

struct UnkBossActionDef_l3ad4dc {
    u8 pad_0x0[0x30];
    u64 hash;
};

struct UnkBossAction_l3ad4dc {
    UnkBossActionDef_l3ad4dc* def;
};

struct UnkBossAI_l3ad4dc {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkBossOwner_l3ad4dc* owner;  // 0x30

    UnkBossAction_l3ad4dc* vf_0x7f0() {
        return reinterpret_cast<UnkBossAction_l3ad4dc* (*)(UnkBossAI_l3ad4dc*)>(vtable[0x7f0 / 8])(this);
    }
    void vf_0x7f8(s32 index) {
        reinterpret_cast<void (*)(UnkBossAI_l3ad4dc*, s32)>(vtable[0x7f8 / 8])(this, index);
    }
    bool vf_0x808() { return reinterpret_cast<bool (*)(UnkBossAI_l3ad4dc*)>(vtable[0x808 / 8])(this); }
};

// ActionBlendTime (game/AnimTime.h) with its time flattened.
struct UnkBlendTime_l3ad4dc {
    s64 bone_mask_id;
    f32 value;
    AnimTimeUnit unit;
};

static inline bool Send_l3ad4dc(void* target, u64 hash, UnkBlendTime_l3ad4dc blend) {
    base::reflection::UnkReflTypeIdArg mode;
    mode.id = 0;
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    return CAnimationComponent_SendActionToTrack(target, hash, 0xf4061ff25a2163d6, &mode, &blend, &g_anim_time_ref_start, &mask);
}

bool fn_71003ad4dc(UnkSelf_71003ad45c* self, s32 index, f32 value) {
    if (!self->field_0x14908->field_0x50e)
        return false;
    UnkBossAI_l3ad4dc* ai = reinterpret_cast<UnkBossAI_l3ad4dc*>(self);
    if (!ai->vf_0x808())
        return false;
    if (!ai->owner)
        return false;
    void* target = ai->owner->animation;
    if (!target)
        return false;
    u64 hash = ai->vf_0x7f0()->def->hash;
    if (Send_l3ad4dc(target, hash, {kNoBoneMask, value, kAnimTimeSeconds})) {
        ai->vf_0x7f8(index);
        return true;
    }
    self->field_0x14804 = index;
    return false;
}
