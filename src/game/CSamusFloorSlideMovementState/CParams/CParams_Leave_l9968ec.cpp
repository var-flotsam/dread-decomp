// CSamusFloorSlideMovementState (unit 1459): leaves the slide. When the movement is still moving
// (+0xf9) it requests one movement state and pushes the movement on at its speed in the direction it
// faces; otherwise it requests another.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/CAbilityGhostAura.h"
#include "game/CMovementComponent.h"
#include "game/UnkStateParams.h"
#include "game/UnkTU1455.h"
#include "game/UnkTU1501.h"
#include "types.h"

struct UnkLeaveMovement_l9968ec {
    u8 pad_0x0[0xf9];
    bool moving;  // 0xf9
    u8 pad_0xfa[0x12];
    f32 facing;  // 0x10c
    u8 pad_0x110[0xcc];
    f32 field_0x1dc;
    f32 field_0x1e0;
};
static_assert(__builtin_offsetof(UnkLeaveMovement_l9968ec, field_0x1dc) == 0x1dc, "layout");

struct UnkLeaveState_l9968ec {
    void* vtable;
    UnkAirTarget_B71a6* target;  // 0x8
    u8 pad_0x10[0x28];
    UnkLeaveMovement_l9968ec* movement;  // 0x38
};

struct UnkMove_b152;

static inline s32 Sign(f32 v) {
    return (v > 0.0f) - (v < 0.0f);
}

void fn_71009968ec(UnkLeaveState_l9968ec* self) {
    if (self->movement->moving) {
        UnkStateParams params(g_unk_7101a22ce8 + 0x10);
        fn_710098ae04(self->target, reinterpret_cast<UnkAirRequest_B71a6*>(&params));
        base::math::CVector3D push;
        push.y = self->movement->field_0x1dc;
        push.z = self->movement->field_0x1e0;
        f32 speed = fn_71009e754c(reinterpret_cast<UnkMove_b152*>(self->movement));
        push.x = speed * Sign(self->movement->facing);
        fn_71010d08d4(reinterpret_cast<UnkMovement_71010d08d4*>(self->movement),
                      reinterpret_cast<const UnkMovementVec_71010d08d4*>(&push), true);
    } else {
        UnkStateParams params(reinterpret_cast<char*>(g_unk_7101a22d18) + 0x10);
        fn_710098ae04(self->target, reinterpret_cast<UnkAirRequest_B71a6*>(&params));
    }
}
