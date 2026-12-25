// behaviortree::CInFuryPatrolAction's unit (tools/tu_map.py unit 486): the update step. Returns 3 while the actor's
// movement is in state 4 or it plays a turn track; otherwise sends the track named at +0x90, returns 3 when that
// track stopped, clears the owner's blackboard flag and returns 7.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAbilityShinespark.h"
#include "game/CAnimationComponent.h"
#include "game/CBlackboard.h"
#include "game/CEnemyMovement.h"
#include "game/UnkActionSend.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTUProperty.h"
#include "game/UnkTypedValue.h"
#include "game/behaviortree/CBehavior.h"
#include "types.h"

using base::global::CStrId;

struct UnkInFuryOwner_l389ccc {
    u8 pad_0x0[0x1260];
    CBlackboard blackboard;  // 0x1260
};

struct UnkInFuryActor_l389ccc {
    u8 pad_0x0[0x218];
    void* movement;                    // 0x218
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkInFuryPatrol_l389ccc {
    u8 pad_0x0[0x18];
    UnkInFuryActor_l389ccc* actor;  // 0x18
    u8 pad_0x20[0x10];
    UnkInFuryOwner_l389ccc* owner;  // 0x30
    u8 pad_0x38[0x90 - 0x38];
    CStrId anim;  // 0x90
    u8 pad_0x98[8];
    bool anim_started;  // 0xa0
    u8 pad_0xa1[7];
    bool plays_anim_on_abort;  // 0xa8
};
static_assert(__builtin_offsetof(UnkInFuryPatrol_l389ccc, plays_anim_on_abort) == 0xa8, "layout");

// Reads the flag `name` in the section `section` into `out`; false when the section or the flag is missing.
static inline bool ReadFlag_l389ccc(CBlackboard* blackboard, const CStrId& section, const CStrId& name, bool* out) {
    if (CBlackboard::CSection* s = fn_7101047270(blackboard, section))
        return fn_710006d11c(s, &name, out);
    return false;
}

// Stores the flag `value` points to under `name` in the section `section`, unless the blackboard is locked.
static inline void SetFlag_l389ccc(CBlackboard* blackboard, const CStrId& section, const CStrId& name,
                                   bool* value) {
    if (CBlackboard::CSection* s = fn_71010472e0(blackboard, section)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<bool>();
            v.value = value;
            fn_7100332c80(s, reinterpret_cast<UnkPropertyName*>(const_cast<CStrId*>(&name)), &v);
        }
    }
}

// Whether both hold; both are read first.
static inline bool Both(bool a, bool b) {
    return a && b;
}

u32 fn_7100389ccc(UnkInFuryPatrol_l389ccc* self) {
    UnkInFuryActor_l389ccc* actor = self->actor;
    UnkAnimationComponent* animation = actor ? actor->animation : nullptr;
    void* movement = actor->movement;
    if ((movement && fn_71010cc3a4(movement) == 4) ||
        (animation && fn_710117b348(animation, fn_7100d2b3a8()))) {
        self->plays_anim_on_abort = false;
        return 3;
    }
    u64 track = self->anim.data->Key();
    if (!self->anim_started) {
        CStrId current = *fn_7101177ae8(animation, 0xf4061ff25a2163d6);
        if (current.data->Key() == 0xe2ea001660c8ac66)
            self->plays_anim_on_abort = false;
    }
    if (track != ~0ull && Both(animation != nullptr, self->plays_anim_on_abort) && !self->anim_started) {
        if (UnkSendAction(animation, track, 0xf4061ff25a2163d6, 0, base::global::timeline::AllLayers().bits))
            self->anim_started = true;
    }
    if (Both(animation != nullptr, self->anim_started)) {
        if (fn_7101177ae8(animation, 0xf4061ff25a2163d6)->data->Key() == track &&
            !fn_71011782ec(animation, 0xf4061ff25a2163d6))
            return 3;
    }
    bool set = false;
    if (UnkInFuryOwner_l389ccc* owner = self->owner) {
        CBlackboard* blackboard = &owner->blackboard;
        if (ReadFlag_l389ccc(blackboard, g_unk_71726b7cb8, GameManagerIdTable().field_0x8f0, &set) && set) {
            const CStrId& name = GameManagerIdTable().field_0x8f0;
            bool off = false;
            SetFlag_l389ccc(blackboard, g_unk_71726b7cb8, name, &off);
        }
    }
    return 7;
}
