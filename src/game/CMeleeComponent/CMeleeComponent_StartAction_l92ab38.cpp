// CMeleeComponent (unit 1421): starts the melee action on the owner's character class. The action is
// the component's own id, else the one the owner's action source names, else one picked from the
// owner's movement state (morph ball, wall, facing); it is sent with mode 3 when it is forced or
// already playing, 1 otherwise.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAnimationComponent.h"
#include "game/CMeleeComponent.h"
#include "game/UnkAimTunable.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU437.h"
#include "game/UnkTUInit.h"
#include "reflected/CCharClassForceMeleeActionTrack.h"
#include "reflected/CCharClassRunNearWallTrack.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

// The unit's data (its statics, merged into one block).
struct UnkMeleeTU {
    UnkTUHeader header;
    CStrId mb2;                    // 0x18
    CStrId climb2;                 // 0x20
    CFilePathStrId block_fx;       // 0x28
    CStrId melee_run;              // 0x30
    CStrId melee_mb_run;           // 0x38
    CStrId melee_trail;            // 0x40
    CStrId melee_trail_dash;       // 0x48
    CStrId melee_trail_end;        // 0x50
    CStrId melee_trail_end_dash;   // 0x58
    u8 field_0x60[0x290 - 0x60];
    UnkReflType type;              // 0x290
};

// The game manager's state flags as read here.
struct UnkMeleeGameState_l92ab38 {
    u8 pad_0x0[0xc4];
    bool field_0xc4;
    u8 pad_0xc5;
    bool field_0xc6;
    u8 pad_0xc7;
    s32 field_0xc8;
    u8 pad_0xcc[0x40];
    bool field_0x10c;
};

struct UnkMeleeFacing_l92ab38 {
    u8 pad_0x0[0x9ec];
    f32 x;  // 0x9ec
    f32 y;  // 0x9f0
    f32 z;  // 0x9f4
};

struct UnkMeleeMovement_l92ab38 {
    u8 pad_0x0[0xf9];
    bool field_0xf9;
    u8 pad_0xfa[0x10c - 0xfa];
    f32 field_0x10c;
    u8 pad_0x110[0x7e4 - 0x110];
    bool field_0x7e4;
};

struct UnkMeleeActionSource_l92ab38 {
    virtual void vf_0x0();
    // vtable slot 0x3d0: the action id it names.
    const CStrId& vf_0x3d0() {
        return reinterpret_cast<const CStrId& (*)(UnkMeleeActionSource_l92ab38*)>((*reinterpret_cast<void***>(this))[0x3d0 / 8])(this);
    }
};

struct UnkMeleeAim_l92ab38 {
    u8 pad_0x0[0x360];
    bool field_0x360;
};

struct UnkMeleeActionOwner_l92ab38 {
    u8 pad_0x0[0x1d8];
    UnkMeleeFacing_l92ab38* facing;  // 0x1d8
    u8 pad_0x1e0[0x200 - 0x1e0];
    UnkMeleeActionSource_l92ab38* source;  // 0x200
    UnkMeleeMovement_l92ab38* movement;    // 0x208
    u8 pad_0x210[0x220 - 0x210];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x2b0 - 0x228];
    UnkMeleeAim_l92ab38* aim;  // 0x2b0
};

struct UnkMeleeComponent_l92ab38 {
    u8 pad_0x0[0x30];
    UnkMeleeActionOwner_l92ab38* owner;
    u8 pad_0x38[0x9c - 0x38];
    f32 field_0x9c;
    u8 pad_0xa0[0x1e8 - 0xa0];
    bool has_action;  // 0x1e8
    CStrId action;    // 0x1f0
};

inline bool IsEmpty_l92ab38(const CStrId& id) {
    return id.data == &g_string_pool->empty;
}

static inline bool HasTrack(UnkAnimationComponent* anim, const CStrId& name) {
    return CAnimationComponent_IsPlayingActionNameContaining(reinterpret_cast<UnkStruct_710117af10*>(anim),
                         reinterpret_cast<UnkCls_710117af10**>(const_cast<CStrId*>(&name)), false);
}

static inline bool NearZero(f32 v, f32 eps) {
    return v - eps <= 0.0f && v + eps >= 0.0f;
}

static inline bool IsBusy(const UnkMeleeGameState_l92ab38* state) {
    return (state->field_0xc8 != 0 || state->field_0x10c) && state->field_0xc4 && !state->field_0xc6;
}

static inline const UnkMeleeGameState_l92ab38* GameState() {
    return reinterpret_cast<const UnkMeleeGameState_l92ab38*>(g_unk_7101d47310);
}

// The table's ids at +0x17a0 this function picks from; its header names only the first.
struct UnkMeleeActionIds_l92ab38 {
    CStrId field_0x17a0;
    CStrId field_0x17a8;
    CStrId field_0x17b0;
    CStrId field_0x17b8;
};

static inline const UnkMeleeActionIds_l92ab38& ActionIds() {
    return reinterpret_cast<const UnkMeleeActionIds_l92ab38&>(GameManagerIdTable().field_0x17a0);
}

// The action for how the owner moves.
static inline const CStrId* PickAction(UnkMeleeComponent_l92ab38* self, UnkAnimationComponent* anim,
                                       UnkMeleeMovement_l92ab38* movement) {
    UnkMeleeTU& tu = g_unk_7172738588;
    if (HasTrack(anim, tu.mb2) && !HasTrack(anim, tu.climb2)) {
        if (movement->field_0xf9)
            return &ActionIds().field_0x17a0;
        if (movement->field_0x7e4 || IsBusy(GameState()))
            return &GameManagerIdTable().field_0x1770;
        if (!HasTrack(anim, GameManagerIdTable().field_0x1e50))
            return &ActionIds().field_0x17b8;
        return fn_710117b348(anim, fn_7100d14318()) ? &tu.melee_mb_run : &tu.melee_run;
    }
    if (movement->field_0xf9)
        return &ActionIds().field_0x17a0;
    if (fn_71009e12d0(movement))
        return &ActionIds().field_0x17a8;
    if (UnkMeleeFacing_l92ab38* facing = self->owner->facing) {
        f32 angle;
        if (NearZero(facing->z, 0.001f)) {
            angle = -3.14159274f;
        } else {
            angle = atan2f(facing->y, fabsf(facing->x));
        }
        if (!(angle <= g_tunable_aim.field_0xa8) || !(angle >= g_tunable_aim.field_0xb8))
            return &GameManagerIdTable().field_0x1770;
    } else if (NearZero(fabsf(movement->field_0x10c), 0.1f)) {
        return &GameManagerIdTable().field_0x1770;
    }
    if (fn_710117b348(anim, CCharClassRunNearWallTrack::refl_GetClass()) || self->owner->aim->field_0x360 ||
        fn_7100df5740(g_unk_7101d47310) || IsBusy(GameState()))
        return &GameManagerIdTable().field_0x1770;
    return &tu.melee_run;
}

// The action the component or its owner's action source names (the empty id when neither does).
static inline const CStrId& CurrentAction(UnkMeleeComponent_l92ab38* self) {
    if (self->has_action)
        return self->action;
    UnkMeleeActionSource_l92ab38* source = self->owner->source;
    return source ? source->vf_0x3d0() : CStrId::Empty();
}

static inline UnkMeleeMovement_l92ab38* Movement(UnkMeleeActionOwner_l92ab38* owner) {
    return owner ? owner->movement : nullptr;
}

bool fn_710092ab38(UnkMeleeComponent_l92ab38* self) {
    UnkAnimationComponent* anim = self->owner->animation;
    if (!anim)
        return false;

    const CStrId* action = &CurrentAction(self);
    UnkMeleeMovement_l92ab38* movement = Movement(self->owner);
    base::reflection::UnkReflTypeIdArg mode;
    bool unnamed = IsEmpty_l92ab38(*action);
    if (movement && unnamed)
        action = PickAction(self, anim, movement);
    if (IsEmpty_l92ab38(*action))
        return false;

    // Sent with 3 when it is forced or playing already.
    u32 how = 1;
    if (fn_710117b348(anim, CCharClassForceMeleeActionTrack::refl_GetClass()) || self->field_0x9c == -3.40282347e+38f ||
        fn_710117ae38(anim, action->data->Key(), false))
        how = 3;
    u64 hash = action->data->Key();
    mode.id = how;
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    return CAnimationComponent_SendActionToTrack(anim, hash, 0xf4061ff25a2163d6, &mode, &g_action_blend_time_default,
                                                 &g_anim_time_ref_start, &mask);
}
