// Unit 1454 (tools/tu_map.py): the grapple swing's step. Takes a newly requested value (fn_7100985774), else sends
// the owner's animation component the swing action that fits the swing's mode, the rope and the action now playing,
// then advances the swing and pulls the rope while the first mode runs.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CSamusGrappleMovementState.h"
#include "game/UnkActionSend.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkGrappleSwing_TU1454.h"
#include "game/UnkTU1450.h"
#include "game/UnkTU1454.h"
#include "game/UnkTU1730.h"
#include "types.h"

using base::global::CStrId;
using base::global::timeline::AllLayers;

// CSamusGrappleMovementState::CTunableSamusGrappleMovementState, the tunable g_tunable_samus_grapple_movement_state is.
struct UnkGrappleTunable_l9868dc {
    u8 pad_0x0[0x58];
    f32 max_time;  // 0x58
    u8 pad_0x5c[0x80 - 0x5c];
    bool bSwingPlayAnimations;
};

static inline const UnkGrappleTunable_l9868dc& GrappleTunable() {
    return reinterpret_cast<const UnkGrappleTunable_l9868dc&>(g_tunable_samus_grapple_movement_state);
}

// The run a swing keeps from +0x3c0 on.
struct UnkSwingRun_l9868dc {
    bool active;
    f32 dir;
    s32 mode;
    f32 timer;

    bool InMode(s32 wanted) const {
        return mode != 0 && active && timer <= GrappleTunable().max_time && mode == wanted;
    }
};

static inline const UnkSwingRun_l9868dc& Run(const UnkGrappleSwing_TU1454* self) {
    return reinterpret_cast<const UnkSwingRun_l9868dc&>(self->active);
}

struct UnkGrappleOwner_l9868dc {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;
};

// A CCharClassGrappleTrack as the swing reads it: the name of the swing action it plays.
struct UnkGrappleTrack_l9868dc {
    u8 pad_0x0[0x28];
    CStrId action;
};

static const u64 kMainTrack = 0xf4061ff25a2163d6;

static inline UnkAnimationComponent* Animation(UnkGrappleSwing_TU1454* self) {
    return reinterpret_cast<UnkGrappleOwner_l9868dc*>(fn_710097f1b8(reinterpret_cast<UnkUnit1452_b56*>(self)))
        ->animation;
}

// The key of one of the id table's action names.
static inline u64 TableKey(CStrId UnkGameManagerIdTable::*name) {
    return (GameManagerIdTable().*name).data->Key();
}

static inline bool IsPlaying(UnkAnimationComponent* animation, CStrId UnkGameManagerIdTable::*action) {
    return fn_710117ae38(animation, TableKey(action), false);
}

// Whether the swing runs and its time is not over.
static inline bool IsRunning(const UnkGrappleSwing_TU1454* self) {
    return self->mode != 0 && self->active && self->timer <= GrappleTunable().max_time;
}

// Positive when the rope swings away from the side it hangs on, negative when it swings back.
static inline f32 SwingSide(const UnkGrappleRope_TU1454& rope) {
    return rope.field_0x0 * rope.field_0x3c;
}

// The blend into the swing out of the action now playing: a late one takes the default time.
static inline AnimTime SwingBlendTime(UnkAnimationComponent* animation) {
    if (IsPlaying(animation, &UnkGameManagerIdTable::field_0x1270))
        return AnimTime{fn_7101177ea0(animation, kMainTrack) <= 15.0f ? 0.24f : -1.0f, kAnimTimeSeconds};
    return AnimTime{-1.0f, kAnimTimeSeconds};
}

void fn_71009868dc(UnkGrappleSwing_TU1454* self, const UnkGrappleInput_TU1454* input) {
    s32 requested = input->requested;
    if (requested != 0) {
        self->field_0x3e9 = true;
        self->requested_value = requested;
    }
    if (!self->field_0x3e9 || !fn_7100985774(reinterpret_cast<Unk_l985774*>(self))) {
        const UnkGrappleRope_TU1454& rope = input->rope;
        if (!IsRunning(self) && rope.field_0x49 && rope.field_0x48) {
            self->machine.Request(1);
            if (GrappleTunable().bSwingPlayAnimations) {
                UnkAnimationComponent* animation = Animation(self);
                UnkTrackQuery query = {fn_7100d001f8(), nullptr, -1.0f};
                fn_710117b08c(animation, &query);
                auto* track = reinterpret_cast<UnkGrappleTrack_l9868dc*>(query.result);
                if (track && track->action.data != &g_string_pool->empty) {
                    u64 action = track->action.data->Key();
                    UnkSendAction(animation, action, kMainTrack, 1, AllLayers().bits);
                } else {
                    u64 action = TableKey(&UnkGameManagerIdTable::field_0x1290);
                    UnkSendAction(animation, action, kMainTrack, 1, AllLayers().bits);
                }
            }
        } else if (Run(self).InMode(2) || (input->kind == 2 && self->current_value != 2)) {
            UnkAnimationComponent* animation = Animation(self);
            u64 action = TableKey(&UnkGameManagerIdTable::field_0x1248);
            UnkSendAction(animation, action, kMainTrack, 1, AllLayers().bits);
        } else {
            UnkAnimationComponent* animation = Animation(self);
            if (IsPlaying(animation, &UnkGameManagerIdTable::field_0x12a8)) {
                if (!rope.field_0x48 && SwingSide(rope) >= 0.0f) {
                    u64 action = TableKey(&UnkGameManagerIdTable::field_0x1238);
                    UnkSendAction(animation, action, kMainTrack, 0, AllLayers().bits);
                }
            } else if (IsPlaying(animation, &UnkGameManagerIdTable::field_0x1230) ||
                       IsPlaying(animation, &UnkGameManagerIdTable::field_0x1270)) {
                if (SwingSide(rope) >= 0.0f) {
                    AnimTime time = SwingBlendTime(animation);
                    u64 action = TableKey(&UnkGameManagerIdTable::field_0x1238);
                    UnkSendAction(animation, action, kMainTrack, 1, ActionBlendTime{kNoBoneMask, time},
                                  g_anim_time_ref_start, AllLayers().bits);
                }
            } else if (IsPlaying(animation, &UnkGameManagerIdTable::field_0x1268) ||
                       IsPlaying(animation, &UnkGameManagerIdTable::field_0x1238)) {
                if (SwingSide(rope) < 0.0f) {
                    u64 action = TableKey(&UnkGameManagerIdTable::field_0x1270);
                    UnkSendAction(animation, action, kMainTrack, 0, AllLayers().bits);
                }
            } else if (IsPlaying(animation, &UnkGameManagerIdTable::field_0x1248)) {
                if (rope.field_0x48) {
                    u64 action = TableKey(&UnkGameManagerIdTable::field_0x1290);
                    UnkSendAction(animation, action, kMainTrack, 0, AllLayers().bits);
                } else if (SwingSide(rope) >= 0.0f) {
                    u64 action = TableKey(&UnkGameManagerIdTable::field_0x1238);
                    UnkSendAction(animation, action, kMainTrack, 0, AllLayers().bits);
                } else {
                    u64 action = TableKey(&UnkGameManagerIdTable::field_0x1270);
                    UnkSendAction(animation, action, kMainTrack, 0, AllLayers().bits);
                }
            }
        }
    }

    const f32* dt = input->dt;
    if (fn_7100985390(self, input, &input->rope, dt) && self->mode == 1 && self->delay <= 0.0f)
        fn_710098558c(self, &input->rope, dt);
}
