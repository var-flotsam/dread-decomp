// CAbilityGhostAura's unit: picks the animation action for one of the ability's states from its flags and sends it
// to the owner's animation, blended in after the time the action itself asks for; tells whether it was sent.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/timeline/TLayers.h"
#include "game/CMovementComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkAnimationComponent.h"
#include "types.h"

struct UnkGhostAura_b0040;
struct UnkGhostAura_l312ed4;
f32 fn_7100312ed4(UnkGhostAura_l312ed4* self, const u64* key, f32 threshold);
u64 fn_7100312c08(UnkGhostAura_b0040* self, bool flag, f32* start, bool* straight);

struct UnkDashActionActor_l30b448 {
    u8 pad_0x0[0x208];
    UnkGroundPlayer_b52* movement;  // 0x208
    u8 pad_0x210[0x10];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkDashActionLink_l30b448 {
    u8 pad_0x0[0x30];
    UnkDashActionActor_l30b448* actor;
};

struct UnkDashAction_l30b448 {
    u8 pad_0x0[0xc0];
    UnkDashActionLink_l30b448* link;  // 0xc0
    u8 pad_0xc8[0x438 - 0xc8];
    s32 side;  // 0x438
    u8 pad_0x43c[0xc];
    s32 state;  // 0x448
    u8 pad_0x44c[0x20];
    f32 length;  // 0x46c
    u8 pad_0x470[0x25];
    bool field_0x495;
    u8 pad_0x496[2];
    bool field_0x498;
    bool field_0x499;
    u8 pad_0x49a[2];
    bool field_0x49c;
    bool field_0x49d;
    u8 pad_0x49e[2];
    bool field_0x4a0;
};
static_assert(__builtin_offsetof(UnkDashAction_l30b448, field_0x4a0) == 0x4a0, "layout");

const u64 kNoAction = -1;

// The action that ends the dash, and in *start the time it starts at; none while one of the two flags bars it.
static inline u64 EndAction(UnkDashAction_l30b448* self, bool flag, f32* start) {
    u64 key = kNoAction;
    u64 action;
    if (self->side == 1) {
        if (!flag)
            action = 0xd6efbfc3a147a7fc;
        else if (self->field_0x499 || self->field_0x498)
            action = 0x3f1324e59550c8cb;
        else
            action = !self->field_0x495 ? 0x3f1324e59550c8cb : 0x9072e6e052108693;
    } else {
        if (self->field_0x49d || self->field_0x49c)
            return kNoAction;
        if (!flag)
            action = 0x1f08a38dc8378c2d;
        else if (self->field_0x499 || self->field_0x498)
            action = 0xe73df1db26120f44;
        else
            action = !self->field_0x495 ? 0xe73df1db26120f44 : 0xa6530f738afab46c;
    }
    key = action;
    *start = fn_7100312ed4(reinterpret_cast<UnkGhostAura_l312ed4*>(self), &key, self->length);
    return action;
}

bool fn_710030b448(UnkGhostAura_b0040* aura, s32 state, bool flag) {
    UnkDashAction_l30b448* self = reinterpret_cast<UnkDashAction_l30b448*>(aura);
    if (self->field_0x4a0)
        return false;
    UnkDashActionActor_l30b448* actor = self->link ? self->link->actor : nullptr;
    if (actor && actor->movement && fn_71010d1598(actor->movement))
        return false;

    f32 start = 0.0f;
    u64 action = kNoAction;
    switch (state) {
    case 0:
        if (self->state == 3 || self->state == 4)
            EndAction(self, flag, &start);
        break;
    case 3:
        action = fn_7100312c08(aura, flag, &start, &self->field_0x499);
        break;
    case 4:
        if (self->side == 1)
            action = self->field_0x499 ? 0x3f1324e59550c8cb : flag ? 0xac4de8c66a03a335 : 0x5f67e7ade30f3aeb;
        else
            action = self->field_0x499 ? 0xe73df1db26120f44 : flag ? 0xff448d92ac6368ac : 0x88c7a236f36c893f;
        break;
    case 5:
    case 6:
        action = EndAction(self, flag, &start);
        break;
    }
    if (actor && action != kNoAction) {
        UnkAnimationComponent* animation = actor->animation;
        if (animation && !fn_710117ae38(animation, action, false))
            return UnkSendAction(animation, action, 0xf4061ff25a2163d6, 1, g_action_blend_time_default,
                                 AnimTimeRef{kAnimTimeAbsolute, kAnimTimeFrames, start},
                                 base::global::timeline::AllLayers().bits);
    }
    return false;
}
