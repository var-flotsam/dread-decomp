// CCharacterMovement (unit 1445): resets a movement body from its owner's parameters: the start value,
// the parameters (kept twice, as given and as current), zeroed vectors and an identity transform.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CCharacterMovement.h"
#include "base/math/Matrix44.h"
#include "base/math/CVector.h"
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

// This function's view of the owner and the body the header declares.
struct UnkMoveOwner_l978aa8 {
    u8 pad_0x0[0x38];
    UnkMoveParams_l978aa8 params;  // 0x38
};

struct UnkMoveBody_l978aa8 {
    f32 weight;                            // 0x0
    UnkMoveParams_l978aa8 params;          // 0x4
    base::math::CVector3D offset;          // 0x60
    base::math::CVector3D velocity;        // 0x6c
    base::math::Matrix44 transform;        // 0x78
    UnkMoveParams_l978aa8 initial;         // 0xb8
    u8 field_0x114;
    u8 field_0x115;
    u8 valid;                              // 0x116
};
static_assert(__builtin_offsetof(UnkMoveBody_l978aa8, valid) == 0x116, "layout");

void fn_7100978aa8(UnkBody_l9e13b4* movement_body, UnkOwner_l9e13b4* movement_owner, f32 dt) {
    auto* body = reinterpret_cast<UnkMoveBody_l978aa8*>(movement_body);
    const auto* owner = reinterpret_cast<const UnkMoveOwner_l978aa8*>(movement_owner);
    body->weight = dt;
    body->params = owner->params;
    body->transform = base::math::Matrix44{};
    body->offset.x = 0.0f;
    body->offset.y = 0.0f;
    body->offset.z = 0.0f;
    body->velocity.x = 0.0f;
    body->velocity.y = 0.0f;
    body->velocity.z = 0.0f;
    body->transform.m[15] = 1.0f;
    body->transform.m[10] = 1.0f;
    body->transform.m[5] = 1.0f;
    body->transform.m[0] = 1.0f;
    body->initial = body->params;
    body->field_0x114 = 0;
    body->field_0x115 = 0;
    body->valid = 1;
}
