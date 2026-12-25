// CPullOffGrapplePointComponent unit: fn_710082e5ec resolves the pulled actor's reference on first use, sends
// it the given animation and remembers the animation id as "ActivatableObjectLastAnim" in the component's
// blackboard section.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/CountedRef.h"
#include "base/global/CStrId.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/CGrapplePointComponent.h"
#include "game/CPullOffGrapplePointComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU437.h"
#include "game/UnkTUProperty.h"
#include "game/UnkTypedValue.h"
#include "types.h"

using base::global::CStrId;

struct UnkGrappleUsed_A4_b76;

struct UnkPullOffTarget_l82e5ec {
    u8 pad_0x0[0x220];
    void* animation;
};

struct UnkPullOffHandle_l82e5ec {
    u8 pad_0x0[0x10];
    UnkPullOffTarget_l82e5ec* target;
};

struct UnkPullOffValue_l82e5ec {
    UnkPropertyName name;
    u64 field_0x8;
};

struct UnkPullOff_l82e5ec {
    u8 pad_0x0[0xa0];
    UnkPullOffValue_l82e5ec* values;
    u64* keys;
    u32 count;
    u8 pad_0xb4[0xd0 - 0xb4];
    u8 field_0xd0[0xf8 - 0xd0];
    u32 state;
    u8 pad_0xfc[0x100 - 0xfc];
    base::CountedRef target;

    void SetTarget(const base::UnkRefPtrMember& ref) {
        fn_710031d208(&target, reinterpret_cast<const base::CountedRef*>(&ref));
    }
    UnkPullOffHandle_l82e5ec* Handle() const { return reinterpret_cast<UnkPullOffHandle_l82e5ec*>(target.ptr); }
};

// Stores the id at `value` under `name` in the blackboard section `section` names (unless the
// blackboard is locked).
static inline void SetSectionStrId(CBlackboard* blackboard, const CStrId& section, UnkPropertyName* name, CStrId* value) {
    if (CBlackboard::CSection* s = fn_71010472e0(blackboard, section)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<CStrId>();
            v.value = value;
            fn_7100332c80(s, name, &v);
        }
    }
}

void fn_710082e5ec(void* component, CStrId* anim, CStrId* last) {
    auto* self = static_cast<UnkPullOff_l82e5ec*>(component);
    if (self->state == 1) {
        self->SetTarget(fn_7100353be8(self->field_0xd0));
        self->state = 2;
    }
    UnkPullOffHandle_l82e5ec* handle = self->Handle();
    if (!handle || !handle->target)
        return;
    void* animation = handle->target->animation;
    if (!animation)
        return;

    u64 hash = anim->data->Key();
    base::reflection::UnkReflTypeIdArg mode;
    mode.id = 0;
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(animation, hash,0xf4061ff25a2163d6, &mode, &g_action_blend_time_default,
                                          &g_anim_time_ref_start, &mask);

    UnkGameManager* manager = g_unk_7101d47310;
    CBlackboard* blackboard = &manager->field_0x968;
    CStrId section_id = fn_7100822a1c(reinterpret_cast<UnkGrappleUsed_A4_b76*>(self));
    u64 index = 0;
    u32 count = self->count;
    if (count) {
        u64* keys = self->keys;
        u64 key = (u64)g_unk_7172724fd8.name.data;
        for (; index != count; ++index) {
            if (keys[index] == key)
                break;
        }
    }
    UnkPullOffValue_l82e5ec* values = self->values;
    SetSectionStrId(blackboard, section_id, &values[index].name, last);
}
