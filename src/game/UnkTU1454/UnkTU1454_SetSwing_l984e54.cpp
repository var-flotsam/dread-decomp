// Unit 1454 (tools/tu_map.py): fn_7100984e54 takes a new swing value and kind. Kind 2 hands the grapple state
// its parameters with the tunable's braking friction; kind 1 picks the swing animation (by the value's side,
// the grapple track's name or a table id), sends it to the owner's animation component and keeps the value's
// sign.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CSamusGrappleMovementState.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkGrappleParams_b65a6.h"
#include "game/UnkGrappleSwing_TU1454.h"
#include "game/UnkTU1450.h"
#include "game/UnkTU1454.h"
#include "game/UnkActionSend.h"
#include "types.h"

using base::global::CStrId;

// The grapple state's parameters, as floats.
struct UnkGrappleParams_l984e54 {
    f32 field_0x0;
    f32 friction;
    f32 field_0x8;
    f32 field_0xc;
    f32 field_0x10;
};

struct UnkGrappleStateParams_l984e54 {
    u8 pad_0x0[0xb74];
    UnkGrappleParams_l984e54 params;
};

// CSamusGrappleMovementState::CTunableSamusGrappleMovementState, the tunable g_tunable_samus_grapple_movement_state is.
struct UnkGrappleTunable_l984e54 {
    u8 pad_0x0[0x6c];
    f32 fSwingLongPerpendicularFrictionInImpulseBraking;
    u8 pad_0x70[0x80 - 0x70];
    bool bSwingPlayAnimations;
};

static inline const UnkGrappleTunable_l984e54& GrappleTunable() {
    return reinterpret_cast<const UnkGrappleTunable_l984e54&>(g_tunable_samus_grapple_movement_state);
}

struct UnkTrackRecord_l984e54 {
    u8 pad_0x0[0x20];
    CStrId name;
};

struct UnkOwner_l984e54 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;
};

struct UnkGrappleLink_l984e54 {
    u8 pad_0x0[0x8];
    UnkGrappleStateParams_l984e54* state;
};

struct UnkPair_l984e54 {
    f32 a;
    f32 b;
};

struct Unk_l984e54 {
    u8 pad_0x0[0x8];
    UnkGrappleLink_l984e54* link;
    u8 pad_0x10[0x3c4 - 0x10];
    f32 value;
    s32 kind;
    UnkPair_l984e54 pair;
    u8 pad_0x3d4[0x3e4 - 0x3d4];
    f32 sign;
};
static_assert(__builtin_offsetof(Unk_l984e54, sign) == 0x3e4, "layout");

static inline u64 TableKey(u32 offset) {
    return reinterpret_cast<const CStrId*>(reinterpret_cast<const char*>(&GameManagerIdTable()) + offset)->data->Key();
}

void fn_7100984e54(UnkGrappleSwing_TU1454* swing, const UnkGrappleRope_TU1454* rope, f32 value, s32 kind) {
    Unk_l984e54* self = reinterpret_cast<Unk_l984e54*>(swing);
    self->kind = kind;
    self->value = value;
    self->pair = UnkPair_l984e54{0.0f, 0.0f};
    switch (kind) {
    case 1: {
        UnkOwner_l984e54* owner =
            reinterpret_cast<UnkOwner_l984e54*>(fn_710097f1b8(reinterpret_cast<UnkUnit1452_b56*>(self)));
        if (!GrappleTunable().bSwingPlayAnimations)
            break;
        UnkAnimationComponent* animation = owner->animation;
        if (!(rope->field_0x3c * value < 0.0f)) {
            UnkTrackQuery query = {fn_7100d001f8(), nullptr, -1.0f};
            fn_710117b08c(animation, &query);
            UnkTrackRecord_l984e54* record = reinterpret_cast<UnkTrackRecord_l984e54*>(query.result);
            if (record && record->name.data != &g_string_pool->empty) {
                u64 track_key = record->name.data->Key();
                UnkSendAction(animation, track_key, 0xf4061ff25a2163d6, 1, base::global::timeline::AllLayers().bits);
            } else {
                u64 grapple_key = TableKey(0x1278);
                UnkSendAction(animation, grapple_key, 0xf4061ff25a2163d6, 1, base::global::timeline::AllLayers().bits);
            }
        } else if (rope->field_0x49) {
            u64 side_key = TableKey(0x12a8);
            UnkSendAction(animation, side_key, 0xf4061ff25a2163d6, 1, base::global::timeline::AllLayers().bits);
        } else {
            UnkSendAction(animation, 0x5c3ed5663c71384c, 0xf4061ff25a2163d6, 1,
                          base::global::timeline::AllLayers().bits);
        }
        self->pair.b = 0.0f;
        f32 current = self->value;
        self->sign = (current > 0.0f) - (current < 0.0f);
        break;
    }
    case 2: {
        UnkGrappleStateParams_l984e54* state = self->link ? self->link->state : nullptr;
        UnkGrappleParams_l984e54 params = state->params;
        params.friction = GrappleTunable().fSwingLongPerpendicularFrictionInImpulseBraking;
        CSamusGrappleMovementState_SetParams(reinterpret_cast<UnkGrappleState_b65a6*>(state),
                      reinterpret_cast<const UnkGrappleParams_b65a6*>(&params));
        break;
    }
    }
}
