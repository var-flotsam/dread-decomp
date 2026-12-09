// CChozoWarriorXLandAttack unit: on a kind-1 event for the landing track, turns the owner toward the side its
// target is on (when it would face away, through the navigation object at +0x298) and plays the matching landing
// animation on the owner's animation (+0x220). Names and layouts are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkActor.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

// The directions toward the right and toward the left.
__attribute__((visibility("hidden"))) extern const base::math::Vector3 g_unk_7101649868;
__attribute__((visibility("hidden"))) extern const base::math::Vector3 g_unk_7101649874;

struct UnkTurnQuery_l482f8c {
    void** vtable;
    base::math::Vector3 dir;  // 0x8
    u8 field_0x14;
    u8 pad_0x15[7];
    u8 field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20;
    u64 field_0x28;
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;

    void Init() {
        field_0x1c = 0;
        field_0x34 = 0;
        field_0x20 = 0;
        field_0x28 = 0;
        vtable = g_unk_7101a24b58 + 2;
        field_0x30 = 0;
    }
};

struct UnkTrack_l482f8c {
    u8 pad_0x0[0x30];
    u64 hash;
};

struct UnkTrackHolder_l482f8c {
    u8 pad_0x0[0x38];
    UnkTrack_l482f8c* track;
};

struct UnkEventSource_l482f8c {
    u8 pad_0x0[0x10];
    UnkTrackHolder_l482f8c* holder;
};

struct UnkEvent_l482f8c {
    s32 kind;
    UnkEventSource_l482f8c* source;  // 0x8
};

struct UnkLandAttack_l482f8c {
    u8 pad_0x0[0x8];
    UnkActor* owner;
};

// Plays the landing animation `hash` from its start.
static inline void Send(void* animation, u64 hash, base::reflection::UnkReflTypeIdArg* mode,
                        base::reflection::UnkReflTypeIdArg* mask) {
    mode->id = 0;
    mask->id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(animation, hash, 0xf4061ff25a2163d6ull, mode, &g_action_blend_time_default,
                                          &g_anim_time_ref_start, mask);
}

bool fn_7100482f8c(UnkLandAttack_l482f8c* self, const UnkEvent_l482f8c* event) {
    base::reflection::UnkReflTypeIdArg mode;
    base::math::Vector3 dir;
    base::reflection::UnkReflTypeIdArg mask;
    UnkTurnQuery_l482f8c query;
    base::reflection::UnkReflTypeIdArg turn_mode;
    base::reflection::UnkReflTypeIdArg turn_mask;
    if (event->kind != 1)
        return true;
    if (event->source->holder->track->hash != 0x6dda625e7c0919e0)
        return true;
    UnkActor* target = fn_7100d7c990(self->owner);
    if (!target)
        return true;
    UnkActor* owner = self->owner;
    if (!owner->field_0x220)
        return true;

    dir = target->field_0x44 > owner->field_0x44 ? g_unk_7101649868 : g_unk_7101649874;
    const base::math::Matrix44& m =
        fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(owner->field_0x38));
    f32 facing = m.m[2] * dir.x + m.m[6] * dir.y + m.m[10] * dir.z;
    if (!(facing >= 0.0f)) {
        if (void* nav = self->owner->field_0x298) {
            query.Init();
            query.dir = dir;
            query.field_0x14 = 1;
            fn_71006f4b0c(nav, &query, 1);
        }
        Send(self->owner->field_0x220, 0x349c975ebaf2daf4, &turn_mode, &turn_mask);
    } else {
        Send(self->owner->field_0x220, 0xc14c85fe852e96b7, &mode, &mask);
    }
    return true;
}
