// CSluggerAIComponent unit: one-time setup of the acid ball attack (sends the attack at its notification's
// time, samples the aim bones and initialises the four acid ball animations). Names and layouts are placeholders.
#include "../../game_s7/UnkIter.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkStruct_71007142e8.h"
#include "game/UnkTU1141.h"
#include "reflected/CCharClassAIAttackNotificationEvent.h"
#include "types.h"

struct UnkAimAction_b8fb48;
struct UnkAimSamples_b8fb48;

void fn_7100b8fb48(UnkAimAction_b8fb48* self, const base::math::Matrix44* parent, const u64* bone, UnkAimSamples_b8fb48* out,
                   f32 start, f32 end, f32 step);

struct UnkAimSamplesStorage_l6c5dfc {
    u8 data[0x28];
};

__attribute__((visibility("hidden"))) extern bool g_unk_7172708000;
__attribute__((visibility("hidden"))) extern UnkAimSamplesStorage_l6c5dfc g_unk_7172708028[2];
__attribute__((visibility("hidden"))) extern const u64 g_unk_710164a758;
__attribute__((visibility("hidden"))) extern const u64 g_unk_710164a760;

using UnkEventIter_l6c5dfc = UnkIter<base::global::timeline::CEvent*>;

struct UnkIsAttackNotification_l6c5dfc {
    bool operator()(base::global::timeline::CEvent* event) const {
        return event->refl_GetDynamicClass() == CCharClassAIAttackNotificationEvent::refl_GetClass();
    }
};

// std::find_if, with the predicate by reference.
template <class Iter, class Pred>
static inline Iter FindIf_l6c5dfc(Iter first, Iter last, const Pred& pred) {
    for (; first != last; ++first)
        if (pred(*first))
            break;
    return first;
}

// An animation's events and the frame of each.
struct UnkSluggerNotifications_l6c5dfc {
    u8 pad_0x0[0xa8];
    base::global::timeline::CEvent** events;  // 0xa8
    f32* frames;                              // 0xb0
    u32 count;                                // 0xb8

    UnkEventIter_l6c5dfc begin() { return {events}; }
    UnkEventIter_l6c5dfc end() { return {events + count}; }
    // Reads the frame of the event at `it`; leaves `frame` alone when that is end().
    void ReadFrame(UnkEventIter_l6c5dfc it, f32& frame) {
        if (end() != it)
            frame = frames[static_cast<u32>(it - begin())];
    }
};

struct UnkSluggerAnimation_l6c5dfc {
    u8 pad_0x0[0x30];
    u64 hash;  // 0x30
};

struct UnkSluggerTrack_l6c5dfc {
    u8 pad_0x0[0x38];
    UnkSluggerAnimation_l6c5dfc* animation;  // 0x38
};

struct UnkSluggerOwner_l6c5dfc {
    u8 pad_0x0[0x38];
    base::math::Matrix44 field_0x38;
    u8 pad_0x78[0x220 - 0x38 - sizeof(base::math::Matrix44)];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkSlugger_l6c5dfc {
    u8 pad_0x0[0x30];
    UnkSluggerOwner_l6c5dfc* owner;  // 0x30
};

bool fn_71006c6274(UnkSlugger_l6c5dfc* self, const u64* name, UnkStruct_71007142e8* motion);

static inline bool InitAcidball(UnkSlugger_l6c5dfc* self) {
    if (!self->owner)
        return false;
    UnkAnimationComponent* animation = self->owner->animation;
    if (!animation)
        return false;
    const u64 attack = 0xe8213fb1bac31e81;
    const u64 track = 0xf4061ff25a2163d6;
    UnkSluggerNotifications_l6c5dfc* notifications = static_cast<UnkSluggerNotifications_l6c5dfc*>(
        fn_7101176d34(reinterpret_cast<UnkStruct_7101176ea8*>(animation), reinterpret_cast<void*>(attack)));
    if (!notifications)
        return false;

    UnkEventIter_l6c5dfc found =
        FindIf_l6c5dfc(notifications->begin(), notifications->end(), UnkIsAttackNotification_l6c5dfc());
    f32 frame = -1.0f;
    notifications->ReadFrame(found, frame);

    UnkSluggerTrack_l6c5dfc* slot = static_cast<UnkSluggerTrack_l6c5dfc*>(fn_7101177d2c(animation, track));
    f32 progress = slot ? fn_7101177ea0(animation, track) : -1.0f;

    // Plays the attack from its notification's frame, samples the two aim bones there, then puts back the
    // animation the track was playing.
    bool aimed = false;
    {
        const AnimTimeRef start = {kAnimTimeAbsolute, kAnimTimeFrames, frame};
        if (UnkSendAction(animation, attack, track, 2, g_action_blend_time_zero, start,
                          base::global::timeline::AllLayers().bits)) {
            UnkTrackAction* action = fn_710070d500(CAnimationComponent_FindTrackByNameHash(animation, track));
            if (action && fn_710009d50c(action->vf_0x18(), fn_7100b8f4e8())) {
                UnkAimAction_b8fb48* aim = reinterpret_cast<UnkAimAction_b8fb48*>(action);
                fn_7100b8fb48(aim, &fn_710002614c(&self->owner->field_0x38), &g_unk_710164a758,
                              reinterpret_cast<UnkAimSamples_b8fb48*>(&g_unk_7172708028[0]), 0.0f, 90.0f, 1.0f);
                fn_7100b8fb48(aim, &fn_710002614c(&self->owner->field_0x38), &g_unk_710164a760,
                              reinterpret_cast<UnkAimSamples_b8fb48*>(&g_unk_7172708028[1]), 0.0f, 90.0f, 1.0f);
                aimed = true;
            }
        }
        if (slot && progress >= 0.0f) {
            UnkSendAction(animation, slot->animation->hash, track, 2, g_action_blend_time_zero,
                          AnimTimeRef{kAnimTimeAbsolute, kAnimTimeFrames, progress},
                          base::global::timeline::AllLayers().bits);
        }
    }
    if (!aimed)
        return false;

    u64 fromwalk_init = StringCrc64("attack_acidball_fromwalk_init", 0x1d);
    u64 init = StringCrc64("attack_acidball_init", 0x14);
    u64 fromwalk_turn_init = StringCrc64("attack_acidball_fromwalk_turn_init", 0x22);
    u64 turn_init = StringCrc64("attack_acidball_turn_init", 0x19);
    UnkStruct_71007142e8 motion;
    fn_71007142e8(&motion);
    bool ok = fn_71006c6274(self, &fromwalk_init, &motion);
    ok &= fn_71006c6274(self, &init, &motion);
    ok &= fn_71006c6274(self, &fromwalk_turn_init, &motion);
    ok &= fn_71006c6274(self, &turn_init, &motion);
    return ok;
}

void fn_71006c5dfc(UnkSlugger_l6c5dfc* self) {
    if (g_unk_7172708000)
        return;
    g_unk_7172708000 = InitAcidball(self);
}
