// CEnemyMovement's unit: starts the owner's turn. While the owner already turns, the main track's action is
// sent again with "_reverse" appended, for what is left of it; otherwise the AI turns, or the turn action
// (of the tweak track, or of the AI's turn settings) is sent.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkTunableLine.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/CEvent.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/AnimTime.h"
#include "game/CAnimationComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1134.h"
#include "game/UnkTU2702.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

extern const UnkAnimKey_l38ce9c g_unk_7101649fc8;

static const u64 kMainTrack = 0xf4061ff25a2163d6;

struct UnkTurnOwner_l0cab4c;

// The AI's turn settings: the turn action for an owner.
struct UnkTurnSettings_l0cab4c {
    void** vtable;

    const CStrId* TurnAction(UnkTurnOwner_l0cab4c* owner) {
        return reinterpret_cast<const CStrId* (*)(UnkTurnSettings_l0cab4c*, UnkTurnOwner_l0cab4c*)>(vtable[0x60 / 8])(this, owner);
    }
};

struct UnkTurnAI_l0cab4c {
    void** vtable;
    u8 pad_0x8[0x121e - 0x8];
    bool can_reverse;  // 0x121e
    u8 pad_0x121f[0x1610 - 0x121f];
    UnkTurnSettings_l0cab4c* settings;  // 0x1610

    bool IsTurning() { return reinterpret_cast<bool (*)(UnkTurnAI_l0cab4c*)>(vtable[0x1b8 / 8])(this); }
    void OnTurnStarted() { reinterpret_cast<void (*)(UnkTurnAI_l0cab4c*)>(vtable[0x518 / 8])(this); }
    bool Turn(bool flag) { return reinterpret_cast<bool (*)(UnkTurnAI_l0cab4c*, bool)>(vtable[0x660 / 8])(this, flag); }
};
static_assert(__builtin_offsetof(UnkTurnAI_l0cab4c, settings) == 0x1610, "layout");

struct UnkTurnOwner_l0cab4c {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x18];
    UnkTurnAI_l0cab4c* ai;  // 0x240
};

struct UnkTurnState_l0cab4c {
    void** vtable;

    void OnTurnStarted() { reinterpret_cast<void (*)(UnkTurnState_l0cab4c*)>(vtable[0x90 / 8])(this); }
};

struct UnkTrackTimeline_l0cab4c {
    u8 pad_0x0[0x24];
    s32 frames;  // 0x24
};

struct UnkEnemyMovement_l0cab4c {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkTurnOwner_l0cab4c* owner;  // 0x30
    u8 pad_0x38[0x6f4 - 0x38];
    f32 time;  // 0x6f4
    u8 pad_0x6f8[0x848 - 0x6f8];
    UnkTurnState_l0cab4c* state;  // 0x848

    void vf_0x348() { reinterpret_cast<void (*)(UnkEnemyMovement_l0cab4c*)>(vtable[0x348 / 8])(this); }

    // As fn_71010caa64.
    bool IsTurning() {
        UnkTurnAI_l0cab4c* ai = owner->ai;
        UnkAnimationComponent* animation = owner->animation;
        if (!ai || !animation)
            return false;
        if (fn_71011782ec(animation, kMainTrack))
            return false;
        if (fn_710117b348(animation, fn_7100d14318()) ||
            fn_7101179870(reinterpret_cast<UnkStateSet_1441*>(animation)))
            return true;
        return ai->IsTurning();
    }

    void OnTurnStarted() {
        time = 0.0f;
        vf_0x348();
        if (owner->ai)
            owner->ai->OnTurnStarted();
        if (state)
            state->OnTurnStarted();
    }
};
static_assert(__builtin_offsetof(UnkEnemyMovement_l0cab4c, state) == 0x848, "layout");

// Has the AI play `action` on its path, with the flags by value as the animation requests take them.
inline bool PlayOnPath(UnkTurnAI_l0cab4c* ai, const CStrId* action, UnkFlags_7101176ea8 flags) {
    return fn_7101110964(reinterpret_cast<UnkInPathPatrolAI_l38ce9c*>(ai), action, &g_unk_7101649fc8,
                         reinterpret_cast<const UnkAnimFlags_l38ce9c*>(&flags), -1.0f, 0.0f);
}

bool fn_71010cab4c(UnkEnemyMovement_l0cab4c* self, bool flag) {
    UnkTurnAI_l0cab4c* ai = self->owner->ai;
    if (!ai)
        return false;
    UnkTurnSettings_l0cab4c* settings = ai->settings;
    if (!settings)
        return false;

    if (!self->IsTurning()) {
        if (self->owner->ai && self->owner->ai->Turn(flag))
            return true;

        UnkTrackQuery query = {fn_7100d34868(), nullptr, -1.0f};
        const CStrId* action = nullptr;
        const base::global::StringPoolEntry* name = nullptr;
        if (self->owner->animation) {
            fn_710117b08c(self->owner->animation, &query);
            if (query.result) {
                action = &static_cast<UnkTrackRecord*>(query.result)->sAction;
                name = action->data;
            }
        }
        if (!action || name == &g_string_pool->empty) {
            action = settings->TurnAction(self->owner);
            name = action->data;
        }

        if (name != &g_string_pool->empty &&
            fn_7101176e78(reinterpret_cast<UnkStruct_7101176ea8*>(self->owner->animation),
                          reinterpret_cast<void*>(name->Key()), nullptr)) {
            UnkAnimationComponent* animation = self->owner->animation;
            if (!animation || fn_710117b348(animation, fn_7100bfc588()))
                return false;
            if (!fn_710117b348(animation, fn_7100bfc078())) {
                if (!PlayOnPath(ai, action, flag) &&
                    !UnkSendAction(animation, action->data->Key(), kMainTrack, flag,
                                   base::global::timeline::AllLayers().bits))
                    return false;
            }
        }
        self->OnTurnStarted();
        return true;
    }

    u8 started = 0;
    UnkAnimationComponent* animation = self->owner->animation;
    if (animation && fn_710117b348(animation, fn_7100d2b3a8()) && fn_710117b348(animation, fn_7100bf6df8()) &&
        self->owner->ai->can_reverse) {
        CStrId action = *fn_7101177ae8(animation, kMainTrack);
        UnkTunableLine name;
        CRntString_AssignStrId(name.Str(), &action);
        UnkTunableLine suffix("_reverse");
        u64 key;
        {
            CRntString reversed = CRntString_Concat(name.Str(), suffix.Str());
            fn_7100066630(&key, &reversed);
        }
        s32 done = static_cast<s32>(fn_710070d89c(CAnimationComponent_FindTrackByNameHash(animation, kMainTrack)));
        s32 left = static_cast<UnkTrackTimeline_l0cab4c*>(fn_7101177d2c(animation, kMainTrack))->frames - done;
        const UnkFlags_7101176ea8 flags(flag ? 9 : 8);
        if (const AnimTimeRef start = {kAnimTimeAbsolute, kAnimTimeFrames, static_cast<f32>(left)};
            UnkSendAction(animation, key, kMainTrack, flags, g_action_blend_time_default, start,
                          base::global::timeline::AllLayers().bits)) {
            self->OnTurnStarted();
            started = 1;
        }
    }
    if (started)
        return true;
    return false;
}
