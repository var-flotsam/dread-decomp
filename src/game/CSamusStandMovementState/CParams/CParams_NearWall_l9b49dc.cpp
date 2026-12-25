// CSamusStandMovementState::CParams' unit: whether Samus, moving sideways, runs near a wall: against a steep
// wall in front of her at a height her body spans, or else as the animation's run-near-wall track says.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CCharacterMovement.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1501.h"
#include "reflected/CCharClassRunNearWallTrack.h"
#include "types.h"

// What fn_7100976588 gives here: the body with its vertical extent.
struct UnkBody_l9b49dc {
    void** vtable;
    u8 pad_0x8[0x44 - 0x8];
    f32 bottom;  // 0x44
    u8 pad_0x48[0x4c - 0x48];
    f32 top;  // 0x4c
    u8 pad_0x50[0x60 - 0x50];
    bool dirty;  // 0x60

    void vf_0x98() { reinterpret_cast<void (*)(UnkBody_l9b49dc*)>(vtable[19])(this); }
};

struct UnkModeState_l9b49dc {
    u8 pad_0x0[0x10];
    s32 mode;
};

struct UnkMode_l9b49dc {
    u8 pad_0x0[0x50];
    UnkModeState_l9b49dc* state;  // 0x50
};

struct UnkContact_l9b49dc {
    u8 pad_0x0[0x10];
    void* field_0x10;
};

struct UnkMovement_l9b49dc {
    u8 pad_0x0[0x40];
    f32 speed;  // 0x40
    u8 pad_0x44[0xf9 - 0x44];
    bool field_0xf9;
    u8 pad_0xfa[0x2390 - 0xfa];
    UnkContact_l9b49dc* wall;  // 0x2390
    u8 pad_0x2398[0x23a8 - 0x2398];
    f32 wall_height;  // 0x23a8
    u8 pad_0x23ac[0x23b0 - 0x23ac];
    f32 wall_normal_y;  // 0x23b0
    u8 pad_0x23b4[0x23bc - 0x23b4];
    f32 wall_normal_x;  // 0x23bc
};
static_assert(__builtin_offsetof(UnkMovement_l9b49dc, wall_normal_x) == 0x23bc, "");

struct UnkOwner_l9b49dc {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x2b0 - 0x228];
    UnkMode_l9b49dc* mode;  // 0x2b0
};

struct UnkParams_l9b49dc {
    u8 pad_0x0[0x30];
    UnkOwner_l9b49dc* owner;        // 0x30
    UnkMovement_l9b49dc* movement;  // 0x38
};

// Whether `a` and `b` have strictly opposite signs.
static inline bool Opposite(f32 a, f32 b) { return (a < 0.0f && b > 0.0f) || (a > 0.0f && b < 0.0f); }

static inline bool Steep(f32 v) { return v > 0.9f || v < -0.9f; }

struct UnkStandState_ovb0103;

bool fn_71009b49dc(UnkStandState_ovb0103* state) {
    UnkParams_l9b49dc* self = reinterpret_cast<UnkParams_l9b49dc*>(state);
    bool result = false;
    f32 speed = self->movement->speed;
    if ((speed < 0.0f || speed > 0.0f) && !self->movement->field_0xf9) {
        UnkMode_l9b49dc* mode = self->owner->mode;
        bool busy = fn_71009e12d0(self->movement);
        if (mode && !busy) {
            if (mode->state && mode->state->mode == 2)
                return false;
            UnkMovement_l9b49dc* movement = self->movement;
            if (movement->wall && movement->wall->field_0x10 && Opposite(speed, movement->wall_normal_x)) {
                if (!Steep(movement->wall_normal_y))
                    return false;
                UnkBody_l9b49dc* body =
                    reinterpret_cast<UnkBody_l9b49dc*>(fn_7100976588(reinterpret_cast<UnkFlagged*>(movement)));
                if (!body)
                    return result;
                if (body->dirty)
                    body->vf_0x98();
                f32 height = movement->wall_height;
                if (!(height < body->top && height > body->bottom))
                    return false;
                return true;
            }
            return fn_710117b348(self->owner->animation, CCharClassRunNearWallTrack::refl_GetClass());
        }
    }
    return result;
}
