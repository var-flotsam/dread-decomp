// CSamusAnalogAimMovementState::CParams' unit: picks the aim's animation request (idle when the movement's
// speed is near zero, else walking) and sends its action to the owner's track.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../game_s2/UnkSpitSend.h"
#include "base/math/Matrix44.h"
#include "game/ActionInsertRequest.h"
#include "game/CCharacterMovement.h"
#include "types.h"

struct UnkMovement_l98f300 {
    u8 pad_0x0[0x7c];
    f32 speed;  // 0x7c
};

struct UnkTask_l98f300 {
    u8 pad_0x0[0x10];
    s32 state;  // 0x10
};

struct UnkMode_l98f300 {
    u8 pad_0x0[0x50];
    UnkTask_l98f300* task;  // 0x50
    u8 pad_0x58[0x360 - 0x58];
    bool locked;  // 0x360
};

struct UnkOwner_l98f300 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x220 - 0x78];
    void* animation;  // 0x220
    u8 pad_0x228[0x2b0 - 0x228];
    UnkMode_l98f300* mode;  // 0x2b0
};

struct UnkParams_l98f300 {
    u8 pad_0x0[0x30];
    UnkOwner_l98f300* owner;        // 0x30
    UnkMovement_l98f300* movement;  // 0x38
};

// The movement in the view the request builders take.
static inline UnkTrackMovement_ovb0021* Track(UnkMovement_l98f300* movement) {
    return reinterpret_cast<UnkTrackMovement_ovb0021*>(movement);
}

static inline bool NearZero(f32 v) { return v - 0.001f <= 0.0f && v + 0.001f >= 0.0f; }

static inline void Send(void* animation, u64 hash, base::reflection::UnkReflTypeIdArg* mode,
                        base::reflection::UnkReflTypeIdArg* mask) {
    mode->id = 0;
    mask->id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(animation, hash, 0xf4061ff25a2163d6ull, mode, &g_action_blend_time_default, &g_anim_time_ref_start, mask);
}

void fn_710098f300(UnkParams_l98f300* self) {
    UnkMode_l98f300* mode = self->owner->mode;
    if (mode) {
        if (mode->locked)
            return;
        if (mode->task && mode->task->state == 3)
            return;
    }
    s64 action;
    switch (static_cast<int>(NearZero(self->movement->speed))) {
    case 1:
        action = fn_71009767f4(Track(self->movement), false).action;
        base::reflection::UnkReflTypeIdArg mode_a;
        base::reflection::UnkReflTypeIdArg mask_a;
        if (action != -1)
            Send(self->owner->animation, action, &mode_a, &mask_a);
        break;
    case 0:
        fn_710002614c(&self->owner->transform);
        action = fn_7100976944(Track(self->movement), false).action;
        base::reflection::UnkReflTypeIdArg mode_b;
        base::reflection::UnkReflTypeIdArg mask_b;
        if (action != -1)
            Send(self->owner->animation, action, &mode_b, &mask_b);
        break;
    default:
        break;
    }
}
