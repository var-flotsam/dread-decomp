// CCharacterMovement (unit 1445): starts a MovementStep (game/MovementStep.h) from a time and its owner's transform:
// start and end both that transform, no displacement, an identity rotation and end_valid set.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CCharacterMovement.h"
#include "game/MovementStep.h"
#include "types.h"

struct UnkMoveParams_l978aa8 {
    f32 values[23];

    UnkMoveParams_l978aa8& operator=(const UnkMoveParams_l978aa8& other) {
        if (&other != this) {
            for (u32 i = 0; i < 23; ++i)
                values[i] = other.values[i];
        }
        return *this;
    }
};
static_assert(sizeof(UnkMoveParams_l978aa8) == 0x5c, "layout");

// This function's view of the owner the header declares.
struct UnkMoveOwner_l978aa8 {
    u8 pad_0x0[0x38];
    UnkMoveParams_l978aa8 params;  // 0x38
};

void fn_7100978aa8(UnkBody_l9e13b4* movement_body, UnkOwner_l9e13b4* movement_owner, f32 dt) {
    auto* body = reinterpret_cast<MovementStep*>(movement_body);
    const auto* owner = reinterpret_cast<const UnkMoveOwner_l978aa8*>(movement_owner);
    body->time = dt;
    *reinterpret_cast<UnkMoveParams_l978aa8*>(&body->start) = owner->params;
    body->rotation = base::math::Matrix44{};
    body->full_displacement.x = 0.0f;
    body->full_displacement.y = 0.0f;
    body->full_displacement.z = 0.0f;
    body->displacement.x = 0.0f;
    body->displacement.y = 0.0f;
    body->displacement.z = 0.0f;
    body->rotation.m[15] = 1.0f;
    body->rotation.m[10] = 1.0f;
    body->rotation.m[5] = 1.0f;
    body->rotation.m[0] = 1.0f;
    *reinterpret_cast<UnkMoveParams_l978aa8*>(&body->end) =
        *reinterpret_cast<const UnkMoveParams_l978aa8*>(&body->start);
    body->field_0x114 = 0;
    body->field_0x115 = 0;
    body->end_valid = 1;
}
