// CAbilityGhostAura unit: whether the aura can be used now, given the owner's animation tracks, grab and
// the player's movement state.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "game/CGrabComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkFootstepMovement.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "types.h"

namespace base::reflection {
struct UnkTunable;
}
extern base::reflection::UnkTunable g_tunable_player_movement;  // CPlayerMovement's tunable.

// CCharClassIgnoreGhostAuraTrack as read here: bCancelAbility tested as a byte.
struct UnkAuraIgnoreTrack_l30bf8c {
    u8 pad_0x0[0x18];
    u8 cancel_ability;
};

struct UnkAuraTunable_l30bf8c {
    u8 pad_0x0[0x3d];
    u8 field_0x3d;
};

struct UnkAuraMovementState_l30bf8c {
    u8 pad_0x0[0x10];
    s32 mode;
    u8 pad_0x14[0x1b4 - 0x14];
    f32 field_0x1b4;
};

struct UnkAuraMovement_l30bf8c {
    u8 pad_0x0[0x7e4];
    u8 field_0x7e4;
    u8 pad_0x7e5[0x2d08 - 0x7e5];
    UnkAuraMovementState_l30bf8c* state;
};

struct UnkAuraStatus_l30bf8c {
    u8 pad_0x0[0x3a8];
    u8 field_0x3a8;
};

struct UnkAuraActor_l30bf8c {
    u8 pad_0x0[0x1f8];
    UnkAuraStatus_l30bf8c* status;
    u8 pad_0x200[0x208 - 0x200];
    UnkAuraMovement_l30bf8c* movement;
    u8 pad_0x210[0x220 - 0x210];
    UnkAnimationComponent* animation;
    u8 pad_0x228[0x260 - 0x228];
    void* grab;
};

struct UnkAuraRange_l30bf8c {
    u8 pad_0x0[0x40];
    f32 low;
    f32 high;
};

struct UnkAuraTarget_l30bf8c {
    u8 pad_0x0[0x10];
    UnkAuraRange_l30bf8c* range;
};

struct UnkAuraOwner_l30bf8c {
    u8 pad_0x0[0x30];
    UnkAuraActor_l30bf8c* actor;
    u8 pad_0x38[0xe8 - 0x38];
    UnkAuraTarget_l30bf8c* target;
};

struct UnkGhostAura_l30bf8c {
    u8 pad_0x0[0xc0];
    UnkAuraOwner_l30bf8c* owner;
    u8 pad_0xc8[0x47c - 0xc8];
    f32 field_0x47c;
    u8 pad_0x480[0x497 - 0x480];
    u8 field_0x497;
};

inline bool IsGhostAuraIgnored_l30bf8c(const UnkAuraActor_l30bf8c* actor) {
    UnkTrackQuery query = {fn_7100d0b788(), nullptr, -1.0f};
    fn_710117b08c(actor->animation, &query);
    const UnkAuraIgnoreTrack_l30bf8c* track = reinterpret_cast<const UnkAuraIgnoreTrack_l30bf8c*>(query.result);
    return track != nullptr && track->cancel_ability != 0;
}

// Whether the movement is in a mode of the given kind (its mode read through the shared UnkFootstepMovement).
inline bool IsInMode_l30bf8c(const UnkAuraMovement_l30bf8c* movement, u32 kind) {
    return reinterpret_cast<const UnkFootstepMovement*>(movement)->mode->kind == kind;
}

struct UnkGhostAura_b66a2;

bool fn_710030bf8c(UnkGhostAura_b66a2* aura) {
    const UnkGhostAura_l30bf8c* self = reinterpret_cast<const UnkGhostAura_l30bf8c*>(aura);
    if (self->owner == nullptr || self->owner->actor == nullptr || self->owner->actor->movement == nullptr)
        return false;
    UnkAuraActor_l30bf8c* actor = self->owner->actor;
    UnkAuraMovement_l30bf8c* movement = actor->movement;
    const bool ignored = IsGhostAuraIgnored_l30bf8c(actor);
    const UnkAnimationComponent* animation = actor->animation;
    if (animation == nullptr || ignored)
        return false;
    if (actor->grab != nullptr && fn_710113d83c(actor->grab))
        return false;
    if (!reinterpret_cast<const UnkAuraTunable_l30bf8c&>(g_tunable_player_movement).field_0x3d &&
        movement->field_0x7e4 && !fn_7100df5740(g_unk_7101d47310))
        return false;
    const UnkAuraMovementState_l30bf8c* state = movement->state;
    const s32 mode = state->mode;
    if (state != nullptr && mode == 3 && state->field_0x1b4 >= 0.0f)
        return false;
    if (self->owner->target == nullptr || self->owner->target->range == nullptr)
        return false;
    const UnkAuraRange_l30bf8c* range = self->owner->target->range;
    if (self->field_0x497 && !(range->high >= range->low) && !IsInMode_l30bf8c(movement, 0xd) &&
        !actor->status->field_0x3a8 && !(self->field_0x47c > 0.0f))
        return false;
    return true;
}
