// CSamusStandMovementState::CParams' unit: picks the stand animation request (idle, turning or walking, from
// the movement's speed and facing) and sends it to the owner's animation track.
// Names and layouts are placeholders.
#include "base/math/Matrix44.h"
#include "game/ActionInsertRequest.h"
#include "game/CAnimationComponent.h"
#include "game/CCharacterMovement.h"
#include "game/UnkTU1501.h"
#include "types.h"

struct UnkMovement_l9b3df0 {
    u8 pad_0x0[0x40];
    f32 dir_x;  // 0x40
    f32 dir_y;  // 0x44
    f32 dir_z;  // 0x48
    u8 pad_0x4c[0x7c - 0x4c];
    f32 speed;  // 0x7c
};

struct UnkMode_l9b3df0 {
    u8 pad_0x0[0x360];
    bool locked;  // 0x360
};

struct UnkOwner_l9b3df0 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x220 - 0x78];
    UnkStruct_7101176ea8* animation;  // 0x220
    u8 pad_0x228[0x2b0 - 0x228];
    UnkMode_l9b3df0* mode;  // 0x2b0
};

struct UnkParams_l9b3df0 {
    u8 pad_0x0[0x30];
    UnkOwner_l9b3df0* owner;        // 0x30
    UnkMovement_l9b3df0* movement;  // 0x38
};

ActionInsertRequest fn_71009ed9bc(UnkMovement_l9b3df0* movement, bool flag);

// The movement in the views its units' functions take.
static inline UnkTrackMovement_ovb0021* Track(UnkMovement_l9b3df0* movement) {
    return reinterpret_cast<UnkTrackMovement_ovb0021*>(movement);
}
static inline UnkSamusMovement* Samus(UnkMovement_l9b3df0* movement) {
    return reinterpret_cast<UnkSamusMovement*>(movement);
}

static inline bool NearZero(f32 v) { return v - 0.001f <= 0.0f && v + 0.001f >= 0.0f; }

static inline void Send(UnkParams_l9b3df0* self, const ActionInsertRequest& request) {
    CAnimationComponent_SendActionRequestRecordToTrack(
        self->owner->animation, reinterpret_cast<const UnkRequest_7101176ea8*>(&request), 0xf4061ff25a2163d6);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71009b3df0(UnkParams_l9b3df0* self) {
    UnkMovement_l9b3df0* movement = self->movement;
    if (NearZero(movement->speed)) {
        Send(self, fn_71009767f4(Track(movement), false));
        return;
    }
    UnkMode_l9b3df0* mode = self->owner->mode;
    if (mode && mode->locked)
        return;
    if (fn_71009ea3e4(Samus(movement))) {
        Send(self, fn_71009ed9bc(self->movement, false));
        return;
    }
    f32 x = self->movement->dir_x;
    f32 y = self->movement->dir_y;
    f32 z = self->movement->dir_z;
    const base::math::Matrix44& m = fn_710002614c(&self->owner->transform);
    f32 forward = x * m.m[2] + y * m.m[6] + z * m.m[10];
    if (NearZero(forward) || forward >= 0.0f)
        Send(self, fn_7100976944(Track(self->movement), false));
}
